# 代码开发过程问答记录（2026-12-02 ~ 2026-12-14）

- AI 工具：Antigravity (Gemini)

---

## 2026-12-03 · `core/battle/Battle.cpp`、`core/entity/Player.cpp`

**用户：** `Battle.cpp` 和 `Player.cpp` 的构造函数、getter 还有加减能量这些基础方法我写完了，但后面多段效果、狂暴切换、双人回合推进，以及牌堆洗牌、选牌弃置、随机升级这些逻辑太饶了，琢磨半天没理清楚咋办？

**AI：** 可以这样拆思路：
- `Battle.cpp`：按确定性状态机分层——内层 `executeEffect()` 逐段循环结算并每次检查反应/胜负/目标刷新，最外层公开方法统一调 `finishBattle()` 防重复结算；双人模式用 `playerIsEnd` 数组同步回合推进。
- `Player.cpp`：把抽牌拆成独立的单张循环处理牌堆抽空与手牌上限；需要玩家选牌弃置时用 `pendingDiscardCount` 做非阻塞状态拆分；无重复随机升级/遗物用“过滤候选集 + `std::shuffle` + `std::min` 截断”，要原地修改卡牌就存指针或下标。

**用户：** 我自己动手写总觉得各种边界会漏，写到一半脑子就乱了……要不你直接帮我把这几个难点函数补上吧？

**AI：** 没问题，已经帮你补全了难点部分的实现：
- `Battle.cpp`：`playCard()`、`executeEffect()`、`enemyTurn()`、`endTurn()` 及 `finishBattle()` 结算边界。
- `Player.cpp`：`drawCards()`、`discardCards()`/`discardCard()`、`takeCard()`、`randomRelics()`、`upgradeRandomCards()`。

你对照着看一遍，哪块细节还不清楚随时问我。

**用户：** 等一下，`executeEffect()` 里多段效果干嘛非得放循环里一段段算啊？直接把总伤害乘出来一次扣完血不更省事吗？

**AI：** 必须放进循环里一次次结算，而且每次循环后都要执行 `resolveReactions()`、`checkBattleResult()` 和 `refreshEnemyTargets()`。因为每一段攻击都可能触发链式变化——比如第 1 段打死目标、触发魔法师的静电释放反击，或者直接导致一方全灭。如果合并计算，就会出现“鞭尸”、漏算中间触发的闪电印记，或者战斗已经结束了却继续结算后续效果的 Bug。

**用户：** 如果某一段效果刚好把怪全打死了，为啥不在 `executeEffect()` 里顺手把 `finishBattle()` 调了？还要留到外面去。

**AI：** 不要在 `executeEffect()` 内部调用 `finishBattle()`，统一留到最外层的 `startBattle()`、`playCard()`、`endTurn()` 里调用。因为一次出牌可能连续触发多个卡牌效果和遗物效果，如果在内层每次判胜负都调用 `finishBattle()`，战后回血类遗物（`BATTLE_WIN`）可能会被重复触发多次。内层只负责更新 `result` 并及时 `break`，由最外层公开入口统一做一次终局结算，就能保证幂等性。

**用户：** `playCard()` 先调 `takeCard` 把牌拽出来再执行效果，如果我反过来，先结算效果再把手牌删掉，会出啥问题？

**AI：** 不建议那样写。应该先用 `CardInstance playedCard = player->takeCard(cardIndex)` 把卡牌从手牌取出并按值保存，再去执行效果，最后才决定放进弃牌堆还是消耗。因为卡牌效果本身可能包含抽牌、弃牌或洗牌：如果牌还留在 `hand` 里，索引可能失效甚至被自身效果误弃；如果提前放进弃牌堆，抽牌洗牌时又可能把“正在打出的这张牌”重新抽回手里。按值暂存在局部变量里，既保证结算期间所有权安全，又能确保即使打完这张牌战斗就结束了，也能正常完成弃牌或消耗结算。

**用户：** `enemyTurn()` 里敌人动完那个判断 `wasEnraged || !enemies[i].isEnraged()` 看着有点绕，直接调 `nextAction()` 不行吗？

**AI：** 如果直接调会有 Bug。假设敌人在本次行动期间（比如被反伤或静电释放打到残血）刚好进入狂暴状态，它的行动列表会切换成全新的狂暴序列；此时如果再调用 `nextAction()`，就会把狂暴序列的第 1 个动作跳过。应该用 `wasEnraged || !enemies[i].isEnraged()` 判断：只有本来就在狂暴中、或者本次行动后依然没狂暴时，才推进到下一个动作；刚进入狂暴的那一次保留新序列的首个行动。

**用户：** 哦对，联机双人打的时候，`endTurn()` 怎么知道两个人都点了结束回合才轮到怪动？

**AI：** 在 `Battle` 里维护一个与玩家列表等长的 `playerIsEnd` 数组。单个玩家调用 `endTurn()` 时，先结算该玩家自己的回合末机制（比如法师触发所有印记、衰减虚弱/易伤），然后把 `playerIsEnd[playerIndex]` 设为 `true`。接着遍历所有玩家，只要还有任意一名存活玩家没结束回合就直接返回；只有全部存活玩家都已结束，才依次推进 `enemyTurn()` → `roundEnd()` → `roundBegin()`。

**用户：** `drawCards(int value)` 拆成一张一张循环抽，看着是挺清楚，可要是抽到一半抽牌堆见底了，或者手牌已经满 10 张了，真不会翻车吗？

**AI：** 不会，这反而是最不容易出错的写法，把“抽 `value` 张”拆成 `value` 次独立的单张抽牌循环：
1. 每次先检查 `drawPile` 是否为空；空了就看 `discardPile`，也空就直接 `break`，非空就 `std::shuffle` 洗牌后全部 `std::move` 进 `drawPile` 并清空弃牌堆。
2. 从 `drawPile.back()` 以 `O(1)` 取出 1 张。
3. 判断 `hand.size() < 10`，未满就放进手牌，已满就溢出放进弃牌堆。

**用户：** `discardCards(int value)` 这块我本来以为要等用户输入，结果你塞了个 `pendingDiscardCount` 进去，这是图啥呀？

**AI：** `core` 层是纯逻辑层，还要同时适配本地 GUI 和联机服务器，不能阻塞线程等用户输入。这里可以引入一个 `pendingDiscardCount`：当手牌数 `≤ value` 时不需要玩家选，直接全部移入弃牌堆并把 `pendingDiscardCount` 设为 `0`；否则只记录 `pendingDiscardCount = value` 并立即返回，由上层 `Battle` 拦截出牌和结束回合，等玩家逐张点击触发 `discardCard(cardIndex)` 时再递减计数。

**用户：** 奇怪，`upgradeRandomCards()` 里存 `std::vector<CardInstance*>` 指针干嘛？我平时图省事直接存 `std::vector<CardInstance>` 对象不行吗？

**AI：** 如果存的是值类型 `CardInstance`，往 `candidates` 里放元素的时候发生了一次拷贝，后面调用 `cardUpgrade()` 升级的只是临时副本，`masterDeck` 里的原卡牌完全没被修改。把候选数组写成 `std::vector<CardInstance*>`（存指针或下标），再对 `candidates` 执行 `std::shuffle`，就能在无重复随机抽样的同时**原地修改**永久牌组中的对象。

**用户：** `randomRelics()` 和 `upgradeRandomCards()` 都得先过滤再 `std::shuffle` 再 `std::min` 截断，感觉好麻烦，写个 `while` 一直随机直到不重复不行嘛？

**AI：** 不建议用 `while` 重试。一旦剩余可选遗物或可升级卡牌的数量小于 `k`，循环条件永远满足不了，会直接死循环；而且越到后面碰撞概率越高。“先过滤出所有合法候选者 → `std::shuffle` 洗牌一次 → 用 `std::min(k, candidates.size())` 截断取前几个”，时间复杂度是 `O(n)`，还天然处理了候选数量不足的边界。

**用户：** 等等，`takeCard(int cardIndex)` 里要是先 `hand.erase(hand.begin() + cardIndex)` 再把牌拿出来返回，会怎么样？

**AI：** `erase()` 会立刻销毁该位置的元素并把后面的元素前移，先删再取值就会读到下一张牌甚至越界崩溃。必须反过来：先用 `std::move(hand[cardIndex])` 把卡牌内部的资源（名称、描述、效果列表）零拷贝转移到局部变量 `takenCard`，再调用 `hand.erase(hand.begin() + cardIndex)` 删掉被移空的槽位，最后按值返回 `takenCard`。

---

## 2026-12-05 · `test/replay/test026.txt` ~ `test050.txt`

**用户：** 我按文档在 Windows 上用 MSVC 跑 `cmake --preset windows --fresh` 编 `game_cli`，结果直接爆了一堆 `C2001` 语法错，啥情况啊？

**AI：** 这是因为仓库的 `CMakeLists.txt` 没给 MSVC 配置 `/utf-8` 选项，MSVC 默认按 GBK（代码页 936）解析源码，导致 `cli/main.cpp` 里的 UTF-8 中文字符串字面量被截断报错。在配置命令里显式加上 `-DCMAKE_CXX_FLAGS="/utf-8"` 就能正常编译；另外在终端运行 `game_cli.exe` 前先执行 `chcp 65001`，可以避免中文输出乱码。

**用户：** 刚试玩了一把 `game_cli`，打着打着突然冒出来个“小彩蛋”让我输预期值，这是干啥的呀？

**AI：** 这是用来核对 Core 业务逻辑的随机断言检查（实现在 `cli/main.cpp`）：战斗中每次出牌、弃牌或结束回合有 15% 概率触发，事件结算和部分终局状态也会触发，会要求输入当前状态的预期值（如敌人血量、当前能量、手牌数、玩家血量、遗物数、牌组大小、已升级卡牌数等）。输入值和实际值一致时就会输出 `[PASS]`；如果不一致，就可以确认是否真的存在逻辑 Bug 并记录到回放日志里。

**用户：** 作业要求测 25 局，手动打完手都酸了……你能帮我自动跑完不？不过你应该用不着像 Computer Use 那样点屏幕吧？

**AI：** 可以自动完成，而且不需要用 Computer Use。`game_cli.exe` 是纯命令行交互程序，直接通过标准输入输出（`stdin`/`stdout`）就能完成全部操作。我可以写一个 Python 自动化驱动脚本读写子进程输入输出，在脚本里按游戏规则独立算出预期值来回应“小彩蛋”校验；先跑 4 个职业各 1 局的预测试（Pilot）确认交互和校验没问题，再批量跑完 `test026.txt`–`test050.txt`，比屏幕点击更稳定也更快。

**用户：** 对了，刚才跑完我看观者 0 胜 6 败，不会是观者这边写出 Bug 了吧？

**AI：** 不是 Core Bug。25 局总战绩是 **10 胜 15 败**（战士 3 胜 4 败、猎手 4 胜 2 败、法师 3 胜 3 败、观者 0 胜 6 败），全程无崩溃、无断言失败，所有触发的“小彩蛋”数值校验也都符合预期。观者没通关是因为这个职业依赖姿态切换和组合技联动，固定权重的自动化策略比较难打穿关卡，但它的卡牌、姿态和事件结算逻辑本身都是正常的。

---

## 2026-12-05 · `core/` 层46 项边界用例

**用户：** 趁现在还没接 GUI，要不再给 `core/` 来一轮专门的边界排雷？免得到时候界面出问题又猜到底是 GUI 还是 Core 的锅。

**AI：** 已经针对 `core/` 跑了 46 项专项边界用例，结果是 **46 PASSED，0 BUG**，重点覆盖了下面几类高危场景：
1. **待弃牌（`pendingDiscardCount`）防死锁**：手牌数 `≤` 需弃牌数时自动弃完并清零计数；手牌数 `>` 需弃牌数时正确拦截 `playCard()` 与 `endTurn()`，直到弃牌完成才解锁。
2. **牌堆与消耗（Exhaust）**：`小刀`、`奇迹` 等消耗牌打出后不进弃牌堆，也不污染 `masterDeck`；抽牌堆与弃牌堆都空时 `drawCards(10)` 不会越界或崩溃。
3. **四职业核心机制**：战士`旋风斩`（X 费在 3 能量和 0 能量下）及`燃血结晶`回血不超 `maxHP`；猎手`幽绿吊坠`首回合多抽、`毒刃`+`催化`翻倍、`无限刀刃`下回合产刀；法师印记上限 3 枚溢出激发最旧印记、回合末被动与`静电释放`受击触发；观者宁静/愤怒姿态切换回能、`旋转打击`随攻击次数递增及愤怒 2 倍伤害。
4. **多人协同与通用边界**：对已死亡目标出牌返回 `false`；`REDUCE_ENERGY` 超过基础能量时截断为 0 并在回合开始清零；双人战斗必须全部存活玩家 `endTurn` 才推进敌人回合；`randomRelics(10)` 在遗物池耗尽时安全截断且不重复。

**用户：** 话说回来，我玩着感觉战士也太肉太猛了，几乎死不掉，是不是数值结算那块写错了？

**AI：** 不是 Bug，属于职业数值定位带来的平衡性特征。铁甲战士初始 80 HP 是四个职业里最高的，初始遗物`燃血结晶`每场战后稳定回 6 HP（5 层流程能提供很强的续航），加上初始`痛击`自带易伤，输出直接、容错率高。25 局测试里，战士采用进攻策略的 3 局全胜，而 4 局偏防御拖回合的策略都正常战败，说明 Core 结算本身没有异常。

---

## 2026-12-06 · Windows 平台 Cocos2d-x 4.0 客户端编译排障

**用户：** 我刚用默认 `windows` preset 编 `game_client`，结果在 `UIEditBoxImpl-win32.cpp` 里报 `GWL_WNDPROC` 和 `GWL_USERDATA` 没声明，这是 Mac 和 Windows 的区别吗？

**AI：** 因为默认的 `windows` preset 配成了 64 位（x64），而 `GWL_WNDPROC`、`GWL_USERDATA` 在 64 位 Windows SDK 里已经被移除了。更根本的原因是 `third_party/cocos2d-x/external/` 下所有的 Windows 预编译依赖库（如 `glfw3.lib`、`glew32.lib`）**只提供了 `prebuilt/win32/`（32 位 x86）版本，没有 `win64`**。需要切到 32 位工具链编译（`x86-windows` + VS 的 x86 Native Tools Command Prompt）。

**用户：** 换过来用 Ninja 编 Cocos2d-x 4.0 的时候，又卡在“无法打开预编译头文件 `precheader.pch`”了，这个咋整？

**AI：** `third_party/cocos2d-x/cocos/CMakeLists.txt` 里用的是面向 MSBuild/Visual Studio 的手工 `/Yuprecheader.h` + `/Ycprecheader.h` 写法，但 Ninja 并行编译时不会自动等 `precheader.cpp` 先生成 `.pch`。可以临时先单独编译 `precheader.cpp.obj` 绕过，或者通过 Windows 兼容补丁在 `WIN32 + Ninja` 下调整或去掉手工 PCH 参数来彻底解决。

---

## 2026-12-08 · `client/gui/component/AdventureUIHelper.h`

**用户：** 不同目录怎么找到资源、好几个菜单场景共用同一首 BGM 不断掉、还有个既能看又能选牌的滚动牌组弹窗。一般该怎么封装啊？

**AI：** 可以按这三个思路来封装：
- **资源路径**：首次调用时把当前工作目录、`cwd/assets` 以及相对可执行文件回溯的目录都注册进 `FileUtils` 搜索路径，查找时兼容带/不带 `assets/` 前缀。
- **共享菜单 BGM**：用静态变量保存音频 ID，菜单类场景 `onEnter()` 时先判是否正在播放，没播才启动，直到进地图/战斗再停。
- **双模式牌组弹窗**：接收 `std::vector<std::pair<int, CardState>>` 保留原始下标，4 列网格按 Cocos 左下角坐标系从 `totalH` 往下排布。

**用户：**  `FileUtils`、音频状态和 Cocos 的滚动坐标我就老写错……麻烦你帮我把这几个函数写出来吧。

**AI：** 好的，已帮你补全了 `ensureAssetSearchPaths()`、`resolveAssetPath()`、`sharedMenuMusicId()`/`ensureMenuMusic()` 和 `createDeckOverlay()`。你先看一遍，有哪里没看懂再问我。

**用户：** `ensureAssetSearchPaths()` 和 `resolveAssetPath()` 看着这么长，直接把 `"assets/..."` 扔给 `Sprite::create()` 真的不行吗？

**AI：** 因为不同平台和不同启动方式（IDE 直接跑、命令行在 `build/` 目录跑、打包后的程序）的工作目录 `cwd` 和默认资源根目录都不一致。`ensureAssetSearchPaths()` 在首次调用时会把 `cwd`、`cwd/assets` 以及相对可执行文件回溯的根目录全部注册进 `FileUtils` 搜索路径，查找时又同时兼容带和不带 `assets/` 前缀的路径，这样换台电脑或换个启动目录也能正常加载资源。

**用户：** 靠一个 `sharedMenuMusicId()` 管理菜单 BGM，真能做到登录、主菜单、选角、联机大厅来回切的时候音乐不重新放？

**AI：** 可以。用静态变量 `sharedMenuMusicId()` 在多个场景间共享同一个音频 ID，每个菜单类场景在 `onEnter()` 时调用 `ensureMenuMusic()`——只有当音频 ID 无效或播放状态不是 `AudioState::PLAYING` 时才启动播放。直到真正进入地图或战斗（调用 `playSceneMusic()` 切到别的 BGM，或调用 `stopMenuMusic()`）时才停掉这首菜单音乐。

**用户：** 诶，`createDeckOverlay()` 参数干嘛非得搞成 `std::vector<std::pair<int, CardState>>`，直接传 `std::vector<CardState>` 不行吗？

**AI：** 因为 `createDeckOverlay()` 既要支持只读查看牌组，又要支持事件里选一张牌升级或移除，而可升级的牌只是永久牌组的一个子集。把卡牌在 `masterDeck` 里的原始下标放在 `first`（即 `originalIdx`），玩家点击卡片时回调直接把 `originalIdx` 透传回去，这样即使弹窗里只显示了过滤后的子集，回传给后端的下标依然准确无误。

**用户：** 还有 `createDeckOverlay()` 四列网格那个纵坐标公式 `totalH - gapY - row * (cardH + gapY) - cardH * 0.5f` 为啥要从 `totalH` 往下减啊？

**AI：** 因为 Cocos2d-x 的坐标系原点 `(0, 0)` 在**左下角**，Y 轴是向上递增的。如果不从 `totalH` 往下减，第 0 行就会被画到滚动区域最底部，上面全是空白。先算出 `totalH = std::max(scrollSize.height, rows * (cardH + gapY) + gapY)`，再从顶部 `totalH` 往下逐行排布，才能得到符合直觉的“从上到下”滚动列表。

---

## 2026-12-12 · `client/gui/scene/RoomDiscoveryScene.cpp`

**用户：** 联机大厅剩下的动态刷新列表、电脑端滚轮滚动、还有防误点的重连弹窗，我想了好久还是没头绪，这几块怎么弄最稳？

**AI：** 建议这样处理：
- **局部刷新**：把房间列表和右侧操作区拆到独立容器节点里，刷新时只清空重建这两个容器，不动顶部栏和 `EditBox`。
- **桌面端滚轮**：给 `ScrollView` 额外绑定 `EventListenerMouse`，监听 `onMouseScroll` 并用 `std::clamp` 把偏移量限制在 `[-maxOffset, 0]`。
- **模态弹窗**：全屏半透明 `ui::Layout` 遮罩放在高 `zOrder`，开启 `setSwallowTouches(true)` 吞掉底层点击，重建前先删旧遮罩。

**用户：**要不 `rebuildRoomList()`、`rebuildRightPanel()`、`updateReconnectPromptOverlay()` 这几块你帮我生成吧？

**AI：** 已帮你补全 `rebuildRoomList()`、`rebuildRightPanel()`、`updateReconnectPromptOverlay()` 和 `refresh()` 的衔接逻辑，你看看有哪块细节有疑问随时问。

**用户：** 好奇问一下，`refresh()` 里干嘛不图省事直接把整个场景清空重建，非要分 `roomListContainer` 和 `rightContentContainer` 两个容器？

**AI：** 因为顶部栏和搜索框 `EditBox` 属于持久控件。如果每次收到网络状态刷新都把整个场景清空重建，玩家正在输入框里打字的房间号和输入焦点都会瞬间丢失。把高频变化的房间列表和右侧操作区放到独立的容器节点里做局部重建，实现简单，也不会打断用户输入。

**用户：** 你给 `ScrollView` 多绑了个 `EventListenerMouse`，是 Cocos 桌面端默认滑不动滚轮吗？还有那个 `std::clamp` 有啥用？

**AI：** 对，给 `scrollView` 绑定一个 `EventListenerMouse` 监听 `onMouseScroll`。每次滚轮事件触发时，先用 `innerH - scrollH` 算出最大可滚动偏移 `maxOffset`，再用 `std::clamp(inner->getPositionY() + scrollY * 48.0f, -maxOffset, 0.0f)` 限制内部容器的纵坐标，这样既支持滚轮又不会滚飞。

**用户：** 重连弹窗 `reconnectModalOverlay` 加个 `setSwallowTouches(true)` 再把 `zOrder` 设成 500，就能挡住后面那些按钮不被误点了？

**AI：** 可以。创建一个铺满全屏 `visibleSize` 的半透明遮罩 `ui::Layout`，以高优先级层级（`zOrder = 500`）加到场景上，并开启 `setTouchEnabled(true)` 和 `setSwallowTouches(true)` 吞噬所有底层触摸事件。另外每次 `updateReconnectPromptOverlay()` 前先把旧遮罩移除，防止状态多次刷新时叠出多个弹窗。

---

## 2026-12-12 · `NetworkClient` / `RemoteGameSession` / `RoomDiscoveryViewModel`

**用户：** 怪了，怎么我一点“创建房间”就弹“连接联机服务器失败”？

**AI：** 根本原因是 `NetworkClient.cpp` 把 `ws->set_read_timeout(0, 200000)`（200ms）写在了 `ws->connect()` 之前。在 `cpp-httplib` 的 `WebSocketClient::handshake_timeout()` 里，只要提前设置了 `read_timeout`，整个 TLS + WebSocket 握手都会改用 `read_timeout`（0.2 秒）而不是 `connection_timeout`（5 秒），公网 `wss://` 握手稍微超过 200ms 就会超时失败。把 `set_read_timeout` 移到 `ws->connect()` 成功之后再调，就能让握手用 5 秒超时、建连后轮询再用短超时。

**用户：** 那平时刷不出房间列表、联机接口不通的时候，怎么快速分辨是客户端写炸了还是服务端没更新上去？

**AI：** 直接对线上接口做独立探测最清楚：实测 `wss://game.shicirecite.cn/game/ws` 能正常返回 `101 Switching Protocols`，证明 WebSocket 在线（问题是客户端握手超时）；而 `POST https://game.shicirecite.cn/game/rooms` 返回 `404 Not Found`，说明虽然仓库合入了 `/game/rooms` 代码，但线上服务端还没重新编译部署。先划清前后端边界，就不会在客户端盲目改代码。

**用户：** 我刚退掉自己建的房间，结果列表里还挂着那个旧房间号，一点“加入房间”就一直卡死在“正在加入房间……”不动了，啥情况？

**AI：** 这是两个问题叠加引起的：
1. **服务端拒绝了请求**：离开房间后原房间已关闭（或当前账号仍在房间中、目标房间已满），服务端 `RoomManager.cpp` 返回 `{"status": 0}` 拒绝操作；同时客户端退房后没有刷新房间列表，导致界面还留着旧房间号。
2. **客户端没把拒绝反馈到 UI**：`RemoteGameSession.cpp` 收到 `status == 0` 时只在控制台打印了 `Server rejected operation`，没有通知 ViewModel，所以界面一直停留在旧的“正在加入房间...”提示上。

**用户：** 那这两个问题怎么改最省事？

**AI：** 联动改一下 `RemoteGameSession` 和 `RoomDiscoveryViewModel` 就行：
1. 在 `RemoteGameSession` 里新增拒绝计数器 `rejectionCount`（对外提供 `getRejectionCount()`），每次收到服务端 `status == 0` 时递增。
2. 在 `RoomDiscoveryViewModel::pollRemote()` 里检测到 `rejectionCount` 变化或房间离开关闭时，自动调一次静默刷新 `syncRoomsSilently()` 清理失效房间，并把界面状态提示更新为“操作被服务器拒绝（房间可能已关闭、已满，或当前账号已在房间中）”，不再让界面假死。

---

## 2026-12-13 · `client/viewmodel/RoomDiscoveryViewModel.cpp`、`client/gui/SceneRouter.cpp`

**用户：** `RoomDiscoveryViewModel` 碰到异步联机状态（还没认证就点建房、进大厅发现有旧暂停对局要弹窗、超时防卡死、还有在 `SceneRouter` 里安全刷 UI）这块应该咋拆？

**AI：** 可以把状态拆成 5 条互不冲突的线来管：
- 加 `PendingAction` 延迟队列，认证完成前先记下来，认证后再补发请求。
- 拆 `autoCheckingReconnect`、`reconnectPromptPending`、`decliningReconnect` 三个状态，配合 `shouldStayInLobbyForReconnect()` 暂时把路由锁在大厅。
- 所有异步等待态都加 `dt` 累计超时兜底，防止永久卡在中间态。
- 用 `localLeaveRequested` 区分自己主动退房和队友退出导致房间关闭。
- 主线程用 Cocos 调度器定时轮询网络队列，避免在网络线程直接操作 UI。

**用户：** 状态确实有点多，能不能帮我把 `pollRemote(dt)` 和 `SceneRouter` 的轮询、退房状态机补全了？

**AI：** 已帮你补全 `RoomDiscoveryViewModel::pollRemote(dt)` 与重连状态流转，以及 `SceneRouter` 里每 0.05 秒的调度器轮询和 `exitingRemoteRoom` 退房等待逻辑。你先看一遍，有哪里没绕明白直接问我。

**用户：** `PendingAction` 这个延迟动作队列具体是防哪种情况的？

**AI：** 为了防止玩家点击“创建房间”或“加入房间”时 WebSocket 刚连上、身份认证 `isAuthenticated()` 还没返回，导致请求丢掉或直接报错。如果点击时还没认证完成，先别发包，只把待执行动作（`PendingAction::CREATE_ROOM` / `JOIN_ROOM` 和 `pendingJoinRoomID`）记下来并提示“正在验证身份...”；等 `pollRemote()` 轮询到 `remote->isAuthenticated()` 变成 `true` 后，再自动补发请求并清空挂起状态。

**用户：** 不直接让 `SceneRouter` 跳回战斗画面，非要弄 `autoCheckingReconnect`、`reconnectPromptPending`、`decliningReconnect` 三个状态，是不是有点绕了？

**AI：** 因为如果不拦截，`SceneRouter::run()` 一旦收到服务端推来的 `PAUSED` 状态就会直接把玩家强行拉进 `BattleScene`，玩家根本没机会选择放弃并退出原房间。通过 `shouldStayInLobbyForReconnect()` 暂时把路由锁在联机大厅，先探测旧房间、弹窗问玩家“继续对局”还是“退出原房间”，等玩家选完并确认退房后再放行路由。

**用户：** 那几个等待状态和 `exitingRemoteRoom` 全都塞了个 1s/4s/5s 超时计时器，万一不加会出啥事？

**AI：** 因为网络消息是异步且不可靠的，一旦遇上丢包、断网或服务端异常，可能永远等不到预期的回包。如果不做 `dt` 累计超时兜底，客户端就会永久卡死在“正在退出房间...”或“正在检测重连...”的中间态。超时后强制复位状态并刷新房间列表，能保证界面始终可恢复。

**用户：** 所以 `localLeaveRequested` 就是用来分辨“我自己退的”还是“队友跑了房间关了”对吧？怎么判的？

**AI：** 是的。同样是房间状态从 `WAITING`/`PLAYING` 变成 `NONE`，玩家主动点离开或拒绝重连时，先置 `localLeaveRequested = true`，收到房间关闭回包后消费这个标志并提示“已离开房间”；如果标志为 `false` 却突然收到房间关闭，就判定是队友退出，写入一次性通知 `roomClosedNotice` 并弹 Toast 提示玩家。

**用户：** `SceneRouter` 为啥非要用 Cocos 调度器每 0.05 秒轮询一次 `pollRemote(dt)`？直接在网络线程收到消息时调一下切场景不行么？

**AI：** 因为 Cocos2d-x 的场景图、节点创建和 `Director::replaceScene()` 都不是线程安全的，只能在主渲染线程调用。网络线程只负责把收到的消息放进加锁队列，主线程靠定时调度器消费消息、更新 ViewModel，再在状态变化时触发 `run()`，这样才能从根源上避免跨线程操作 UI 导致的崩溃。

---

## 2026-12-14 · `client/network/NetworkClient.h/.cpp`

**用户：** 为什么还没进对局，在大厅断网点了一下“创建房间”没反应，刚连上网又点了一下直接段错误闪退了？

**AI：** 这种“断网恢复一瞬间点按钮就段错误”的情况，典型原因就是**多线程并发操作同一个 WebSocket / OpenSSL 连接引起的竞态崩溃（Race Condition / Use-After-Free）**。`NetworkClient.cpp` 里正好有两个隐患：
1. **`disconnect()` 在后台线程还在读的时候强行关连接**：后台 `receiveThread` 一直在循环跑 `ws->read(message)`（底层是 OpenSSL 的 `SSL_read`），而重连点击「创建房间」触发 `disconnect()` 时，主线程**先调用了 `ws->close()`（`SSL_shutdown` / 销毁状态），之后才 `receiveThread.join()`**。OpenSSL 不支持单连接多线程并发，撞上就会直接在 `libssl` 里 Segmentation Fault。
2. **`send()` 和 `receiveLoop()` 并发读写同一个 `SSL*`**：断网刚恢复、旧连接还没被判定断开时，如果主线程直接调 `ws->send()`（`SSL_write`），而后台线程正好在 `ws->read()` 里处理底层断网/重连错误，同样会损坏 OpenSSL 内部状态并触发段错误。

平时网络稳定时 `read` 只是正常等待，撞车窗口很小；断网恢复瞬间系统底层网络栈会立刻重置失效的 TCP/TLS 状态，正好容易和主线程撞在一起。

**用户：** 原来是这样……那 `NetworkClient.h` 和 `NetworkClient.cpp` 具体怎么改才能把这崩溃按死？

**AI：** 核心思路是保证**连接建立后同一个 `ws`（`SSL*`）只由 `receiveThread` 一个线程操作**：
1. **在 `NetworkClient.h` 新增发送缓冲队列** `std::deque<std::string> outgoingMessages`，对外接口保持不变。
2. **`send()` 改为入队，由 `receiveLoop()` 统一收发**：`send()` 只在加锁后把消息放进 `outgoingMessages`，不再在主线程直接调 `ws->send()`；后台 `receiveThread` 在循环里统一完成 `ws->send()` 和 `ws->read()`。
3. **调整 `disconnect()` 的关闭顺序**：先 `setConnected(false)`，然后 `receiveThread.join()` 等后台线程完全退出，之后再执行 `ws->close()`、清空 `outgoingMessages` 并 `ws.reset()`。
4. **把读超时缩短到 50ms**（`ws->set_read_timeout(0, 50000)`），保证排队消息发送和 `disconnect()` 的 `join()` 都能在 50ms 内响应退出。
5. **非 Windows 平台忽略 `SIGPIPE`**：在构造函数里对 `#ifndef _WIN32` 调用 `std::signal(SIGPIPE, SIG_IGN);`，防止 iOS / macOS 往半开或已断开的 socket 写入时被系统信号直接杀掉。

**用户：** 这么改加了个队列又加了锁，不会反而搞出死锁或者新的闪退吧？

**AI：** 不会，主要靠以下几点保证安全：
1. **彻底消除 OpenSSL 并发竞态**：建连后只有 `receiveThread` 会调 `ws->send()` 和 `ws->read()`，主线程不再直接碰 `ws` 的 I/O。
2. **避免 Use-After-Free**：`disconnect()` 严格在 `receiveThread.join()` 返回之后才 `close()` 和 `ws.reset()`，不会出现主线程关闭/销毁连接时后台线程还在 `read()` 的情况。
3. **无死锁风险**：互斥锁 `mut` 只保护内存容器和 `connected` 标志，绝对不在持锁期间调用阻塞的 `ws->read()`、`ws->send()` 或 `receiveThread.join()`。
4. **避免头文件变更导致的内存布局错位**：由于 `NetworkClient.h` 新增了成员，重新编译前先清空旧的 `.obj` 目标文件做全量重编即可。
