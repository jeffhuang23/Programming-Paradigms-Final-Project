# 程序设计范式期末项目——Slay the Summit

## 1. 项目简介

**Slay the Summit（迷雾尖塔）** 是一款基于 C++17 与 Cocos2d-x 4.0 开发的跨平台联机卡组构筑 Roguelike 游戏，为程序设计范式课程期末项目，选题为《联机卡组构筑冒险》。

本项目以《杀戮尖塔》为设计参考，融合卡组构筑、回合制战斗、随机地图探索、角色养成及多人协作等游戏机制。玩家可以选择具有不同初始卡组与独特机制的角色，通过战斗、事件、卡牌奖励和遗物收集不断强化自身，最终挑战章节首领。

游戏支持单机冒险与双人联机协作两种模式，客户端覆盖 Windows、macOS、iOS 和 Android 平台，并采用独立的服务端实现账号管理、房间管理及联机战斗状态同步。

在程序设计方面，本项目以面向对象程序设计为基础，采用模块化、分层架构与数据驱动的设计思想，实现游戏核心逻辑、图形用户界面和网络通信的分离。单机与联机模式共享同一套核心游戏规则，并通过多态接口统一客户端战斗交互，以提高代码的可维护性、可扩展性及复用程度。

项目使用 CMake 与 vcpkg 实现跨平台构建及依赖管理，使用 Git 与 GitHub 进行多人协作和版本控制，并结合 GoogleTest 确定性回放测试、大语言模型辅助探索性测试及人工测试，保障游戏逻辑的正确性与程序运行的稳定性。

本项目不仅旨在实现一款功能完整、具有可玩性的卡组构筑游戏，也希望通过完整的软件开发实践，综合运用课程所学的 C++ 语言特性、面向对象设计方法及软件工程思想。

## 2. 团队成员与分工

本项目由三名成员共同完成，按照系统架构、游戏逻辑、界面开发及资源设计等模块进行分工，并通过 Git 与 GitHub 实现并行开发、版本控制及代码集成。

| 团队成员 | 主要职责 | 综合贡献比例 |
| :--- | :--- | :---: |
| 黄晨轩 | 游戏核心层架构设计与主要逻辑实现；ViewModel 层设计与实现；GUI 层基础框架搭建；服务端开发与部署；Windows、macOS、iOS 和 Android 四个平台的适配与构建；项目整体集成与测试。 | 50% |
| 别尔得·木赛 | 游戏策划与机制设计；游戏核心层部分功能实现；GUI 层非战斗界面的设计与实现。 | 25% |
| 金垚 | 游戏美术与音乐资源的选取、整理及配置；游戏核心层部分功能实现；GUI 层战斗界面的设计与实现。 | 25% |

## 3. 开发与运行环境

### 3.1 开发环境

本项目采用跨平台开发方案，以 macOS 为主要开发环境，通过原生编译、交叉编译及平台专用工具链实现不同操作系统下的客户端构建，并在 Linux 环境下完成服务端的构建与部署。

| 项目 | 配置 |
| :--- | :--- |
| 主要开发机 | MacBook Pro |
| 处理器 | Apple M2 Pro |
| 主要开发系统 | macOS |
| 开发工具 | Visual Studio Code、Xcode |
| 主要编程语言 | C++17 |
| 图形框架 | Cocos2d-x 4.0 |
| 构建系统 | CMake 3.20 及以上 |
| 构建工具 | Ninja、Xcode、Gradle |
| 依赖管理 | vcpkg |
| 版本控制 | Git |
| 代码托管 | GitHub |
| 持续集成 | GitHub Actions |
| 自动化测试框架 | GoogleTest |

### 3.2 各平台编译环境

本项目通过 CMake Presets 统一管理不同目标平台的编译配置，通过 vcpkg Triplet 管理不同平台及处理器架构下的第三方依赖，并针对各平台的工具链与运行环境进行适配。

| 目标平台 | 目标架构 | 编译器 | 构建工具 | vcpkg Triplet |
| :--- | :--- | :--- | :--- | :--- |
| Windows | x86 | MSVC | Ninja | `x86-windows` |
| macOS | x86_64 | Apple Clang | Ninja | `x64-osx` |
| macOS（核心层开发与测试） | ARM64 | Apple Clang | Ninja | `arm64-osx` |
| iOS | ARM64 | Apple Clang | Xcode | `arm64-ios` |
| Android | ARM64 | Android NDK Clang | Ninja / Gradle | `arm64-android` |
| Linux（服务端） | x86_64 | GCC | Ninja | `x64-linux` |

各客户端平台的目标运行环境如下：

| 平台 | 目标运行环境及相关配置 |
| :--- | :--- |
| Windows | 支持 x86 应用程序运行的 Windows 系统 |
| macOS | macOS 14.0 至 macOS 27，Apple Silicon 设备通过 Rosetta 2 运行 x86_64 客户端 |
| iOS | iOS 17.0 及以上 |
| Android | Android 9.0（API Level 28）及以上 |

其中，Windows 与 macOS 客户端受 Cocos2d-x 4.0 所提供的预编译依赖库的架构限制，分别采用 x86 与 x86_64 作为目标编译架构。

受 Cocos2d-x 4.0 所提供的预编译依赖库架构限制，本项目目前仅编译 x86 的 Windows 客户端与 x86_64 架构的 macOS 客户端。macOS 客户端在 Apple Silicon 设备上依赖 Rosetta 2 运行。根据 [Apple 官方公告](https://developer.apple.com/cn/news/?id=w5ngl9k2)，macOS 27 将是最后一个提供通用 Rosetta 支持的系统版本。因此，本项目在 macOS 28 及后续版本的运行会受到限制。

Android 平台采用以下工具链与 SDK 配置：

| 项目 | 版本或配置 |
| :--- | :--- |
| Android NDK | 27.0.12077973 |
| Java Development Kit | OpenJDK 17 |
| Gradle | 8.9 |
| Android Gradle Plugin | 8.7.3 |
| Compile SDK | API Level 35 |
| Target SDK | API Level 32 |
| Minimum SDK | API Level 28 |
| Android ABI | `arm64-v8a` |
| C++ 标准库 | `libc++_shared` |

### 3.3 第三方依赖

本项目使用 Git Submodule 管理 Cocos2d-x 与 vcpkg，并采用 vcpkg Manifest Mode 管理主要第三方 C++ 依赖。

| 依赖库 | 版本 | 主要用途 |
| :--- | :--- | :--- |
| Cocos2d-x | 4.0 | 图形渲染、场景管理及用户交互 |
| nlohmann/json | 3.12.0 | 游戏配置解析、网络消息序列化与反序列化 |
| SQLiteCpp | 3.3.3 | SQLite 数据库的 C++ 封装 |
| SQLite | 3.54.1 | 用户数据及登录凭证存储 |
| GoogleTest | 1.18.0 | 自动化测试与回归测试 |
| spdlog | 1.17.0 | 程序运行日志与调试信息记录 |
| fmt | 12.2.1 | 格式化字符串及日志输出 |
| OpenSSL | 3.6.5 | TLS 加密通信支持 |
| cpp-httplib | 0.67.0 | HTTP、HTTPS 及 WebSocket 通信 |

其中，SQLite 与 fmt 作为相关依赖库的间接依赖，由 vcpkg 统一管理。

本项目的 CMake 构建配置、vcpkg 依赖管理配置及部分跨平台构建脚本借助ChatGPT 辅助生成，并由项目成员根据实际开发需求进行调整、调试及验证。各平台的编译目标、依赖配置、工具链选择与构建产物均经过人工检查。

### 3.4 服务端部署环境

本项目采用公网云服务器部署独立联机服务，通过 HTTPS 实现用户认证及相关接口调用，通过 WSS 实现联机房间管理与实时战斗状态同步。

> **备注：** 本项目复用团队成员个人其他项目的云服务器及域名资源，因此服务域名与本项目名称无直接关联。该域名已完成 ICP 备案，本项目通过独立子域名及反向代理实现服务接入，与原有项目分别运行。

| 项目 | 配置 |
| :--- | :--- |
| 部署方式 | 公网云服务器 |
| CPU | 2 vCPU |
| 内存 | 2 GB |
| 操作系统 | Linux |
| 处理器架构 | x86_64 |
| 服务端语言 | C++17 |
| 数据库 | SQLite |
| 服务域名 | `game.shicirecite.cn` |
| HTTPS 服务地址 | `https://game.shicirecite.cn` |
| WebSocket 服务地址 | `wss://game.shicirecite.cn/game/ws` |
| 后端监听地址 | `127.0.0.1:8080` |
| 网络接入方式 | Nginx 反向代理 |
| 加密通信协议 | TLS |

服务端程序仅监听本地地址，通过反向代理对外提供加密网络服务。客户端不直接访问后端监听端口，而是统一通过服务域名与服务端进行通信。

此外，本项目配置了基于 GitHub Actions 的持续集成工作流，在 Ubuntu 24.04 环境下自动完成 Linux x86_64 服务端的依赖配置、编译及构建产物打包，为服务端部署及后续版本更新提供支持。


## 4. 游戏功能与使用说明

### 4.1 单人冒险

1. 在登录界面选择“游客模式（免登录）”，或使用账号登录。在主菜单选择“单人冒险”，选定角色后进入地图。
2. 从可达节点中选择下一站。路线共五层，前段有不同分支，后段汇合至篝火和首领。进入事件后选择选项，涉及指定卡牌的操作还需选择牌组中的卡牌。
3. 战斗时查看敌人意图、当前能量与手牌费用，将手牌拖至界面提示的合法目标。出现弃牌要求时，先将指定数量的手牌拖至弃牌堆，再继续出牌或结束回合。
4. 普通战或精英战获胜后，从候选卡牌中选择一张加入牌组，也可跳过。精英战另有随机遗物奖励。击败首领即通关，角色死亡则冒险失败。主动退出战斗会放弃本次单人冒险进度。

### 4.2 双人联机

在主菜单选择“联机模式”。游客可浏览房间，创建或加入房间需要登录。双方分别选择角色，一人创建房间，另一人刷新列表、选择等待中的房间并加入。第二名玩家加入后直接开始双人首领战，双方共享战斗进度，各自管理手牌和能量。所有存活玩家结束回合后进入敌方行动阶段。

战斗中一方掉线时，另一方等待；掉线玩家使用原账号重新进入联机大厅，可按提示返回未完成的房间。若双方均离线，服务端会删除房间。主动退出房间与暂时断线的处理不同。

### 4.3 核心战斗与效果结算规则

**伤害与护盾。** [普通攻击伤害](core/effect/CharacterEffects.cpp)先将基础值与攻击者力量相加。攻击者处于虚弱状态时乘以 0.75，处于愤怒姿态的观者造成的伤害再乘以 2。受击方若为愤怒姿态的[观者](core/player/Watcher.cpp)，承受的伤害也乘以 2。随后由 [Character::applyDamage()](core/entity/Character.cpp) 处理易伤（乘以 1.5），最后统一向下取整，最低为 0。

护盾可累加，受击时先扣护盾，溢出部分扣除生命值。例如，基础伤害为 6、力量为 1 的虚弱角色攻击有易伤和 3 点护盾的普通目标，伤害为 ⌊(6 + 1) × 0.75 × 1.5⌋ = 7，目标失去全部护盾和 4 点生命值。[玩家](core/entity/Player.cpp)在自身新回合开始时清空护盾，存活敌人的护盾在敌方行动阶段开始时统一清空。

**中毒。** 施毒时将效果值和来源的中毒加成累加到目标身上，[静默猎手](core/player/Silent.cpp)每次额外施加 1 层。回合末，存活角色按当前层数直接失去等量生命值，再减少 1 层。该过程跳过护盾及伤害倍率。消耗中毒造成攻击伤害的效果则先清空目标的中毒层数，以原层数乘以效果值作为基础伤害，再按普通攻击规则结算。

**遗物与回合顺序。** [Battle::triggerRelics()](core/battle/Battle.cpp) 按玩家持有遗物的先后顺序遍历，每件遗物内部按[配置顺序](core/relic/Relic.cpp)执行与当前时机匹配的效果。前一个效果产生的状态立即生效。战斗结束时停止后续普通效果，胜利遗物由结算流程单独处理。

| 触发时机 | 执行顺序与示例 |
| :--- | :--- |
| 战斗开始 | 先初始化角色并开始第一回合，再按玩家顺序触发开场遗物。例如聚能晶石在首回合能量重置后增加 1 点能量。 |
| 打出攻击牌 | 先按卡牌效果列表依次执行，每次执行后处理静电释放等反应并检查胜负。随后按牌计数，多段攻击只计一张。战斗仍在进行时，本回合第三张攻击牌触发淬火宝戒，优先向原目标施毒；无有效目标时随机选择存活敌人。 |
| 玩家结束回合 | 若当前玩家是魔法师，先触发全部印记。各玩家在结束自己的回合时，虚弱和易伤层数各减 1，最低为 0。所有存活玩家均结束回合后，敌方行动。 |
| 敌方行动结束 | 先为本回合未出攻击牌的存活玩家触发相应遗物（如红葡萄回复 3 点生命值），再依次结算玩家和敌人的中毒。每名角色结算中毒后立即检查胜负，若战斗结束则停止。否则继续衰减敌人状态、清理玩家手牌，进入下一回合。 |
| 战斗胜利 | 仅当参战玩家为一人且仍存活时执行胜利遗物效果，例如燃血结晶回复 6 点生命值。 |

上述顺序见 [Battle.cpp](core/battle/Battle.cpp) 的 `startBattle()`、`playCard()`、`endTurn()`、`roundEnd()` 和 `finishBattle()`，遗物数值见 [relics.json](assets/data/relics.json)。

### 4.4 游戏功能扩展

| 扩展功能 | 实现说明 | 源码位置或核查方式 |
| :--- | :--- | :--- |
| 四种可玩角色 | 在两种角色的基础要求上，提供铁甲战士、静默猎手、魔法师和观者四种选择。 | [角色定义](assets/data/players.json)、[职业实现](core/player/) |
| 卡牌与遗物 | 按配置中的唯一 ID 统计，共 31 种卡牌、7 种遗物。升级前后按同一张牌统计。 | [卡牌](assets/data/cards.json)、[遗物](assets/data/relics.json) |
| 随机分支路线 | 根据节点模板生成各层节点，打乱部分节点的顺序并随机连接相邻层。 | [Adventure.cpp](core/adventure/Adventure.cpp) 中的 `generateRandomMap()` |
| 房间发现 | 服务端只列出成员均在线且处于等待状态的房间，客户端支持按房间号筛选。 | [RoomManager.cpp](server/room/RoomManager.cpp)、[RoomDiscoveryScene.cpp](client/gui/scene/RoomDiscoveryScene.cpp) |
| 断线重连 | 按用户 ID 查找仍保留的房间，全员恢复在线后继续战斗。 | `RoomManager::onDisconnect()`、`onReconnect()` 与 [Room.cpp](server/room/Room.cpp) |
| 种子与操作回放 | CLI 记录游戏过程，GoogleTest 读取日志并校验结果。当前 GUI 未提供输入种子、导入日志或逐步复盘的入口。 | [CLI](cli/main.cpp)、[回放测试](test/ReplayTest.cpp)，详见第 8 章。 |

## 5. 系统架构与程序设计

### 5.1 系统总体架构

```mermaid
flowchart TD
    A[GUI/Cocos2d-x] --> |Action| B[ViewModel]
    C[ObservableObject] --> |Notification| A
    B -.-> |Inherits| C
    B <--> |Action/ State| D[SinglePlayer]
    B <--> |Action/ State| E[MultiPlayer]
    D <--> |Adventure State/ Data| F[Core]
    E <--> |Websocket/HTTP Post| G[Server]
    G <--> |Battle State/ Data| F
    G <--> |UserData| H[SQLite]
    I[JsonData] --> F
    J[Assets] --> A
    subgraph sub1[Client]
        A
        B
        C
        D
        E
    end
    subgraph sub2[Data]
        I
        H
        J
    end
    subgraph sub3[Server]
        G
    end
    subgraph sub4[Shared Core]
        F
    end
```

图中的 `SinglePlayer` 与 `MultiPlayer` 表示两条运行路径，`ObservableObject` 对应源码中的 `ObservableViewModel`。单机模式由客户端推进冒险，联机模式由服务端维护战斗，二者均使用 [核心库](core/CMakeLists.txt) 中的 `Battle` 结算出牌、回合和胜负。客户端负责资源展示和输入，服务端负责身份、房间与状态分发。JSON 保存游戏定义，SQLite 保存用户及登录相关数据。

### 5.2 核心层面向对象设计

```mermaid
flowchart TD
    Adventure -->|Owns| Player
    Adventure -->|Composition| Battle
    Adventure -->|Composition| Event
    Adventure -->|Composition| MapNode

    Battle -.->|References| Player
    Battle -->|Composition| Enemy

    Player -.->|Inherits| Character
    Enemy -.->|Inherits| Character

    Ironclad -.->|Inherits| Player
    Silent -.->|Inherits| Player
    Mage -.->|Inherits| Player
    Watcher -.->|Inherits| Player

    Player -->|Composition| CardInstance
    Player -->|Composition| RelicInstance

    CardInstance -->|Composition| CardUpgrade
    Event -->|Composition| EventOption
    RelicInstance -->|Composition| RelicEffect

    Adventure -.->|References| GameDatabase
    Player -.->|References| GameDatabase

    subgraph Characters[Character Hierarchy]
        Character
        Player
        Enemy
        Ironclad
        Silent
        Mage
        Watcher
    end
```

**对象组合与生命周期。** [Adventure](core/adventure/Adventure.h) 以 `std::unique_ptr<Player>` 持有本局角色，以 `std::optional<Battle>` 和 `std::optional<Event>` 表示当前是否存在战斗或事件。进入战斗时原位构造 `Battle`，结算后调用 `battle.reset()`。角色的生命值、牌组和遗物随冒险保留，单场敌人随战斗销毁。

[Battle](core/battle/Battle.h) 按值保存敌人，以 `std::vector<Player*>` 非拥有地引用参战玩家。单机由 `Adventure` 持有玩家，联机由 `Room` 持有玩家，两个入口都可向战斗提供同一种玩家列表。[Player](core/entity/Player.h) 管理牌组及遗物，[CardInstance](core/card/Card.h) 保存效果与可选升级信息。修改某张牌的升级状态无需改写全局卡牌定义。

**规则封装与运行时多态。** [Character](core/entity/Character.h) 为 `Player` 和 `Enemy` 提供生命值、格挡及状态操作。职业类通过 `override` 覆盖有差异的虚函数。例如，静默猎手覆盖 `getPoisonBonus()`，观者在 `applyDamage()` 中处理姿态修正后再调用基类实现（见第 4.3 节）。这样，伤害结算仍共用基类逻辑，调用方无需逐一判断职业。基类虚析构函数保证通过基类指针销毁派生对象时执行相应的析构过程。

### 5.3 Effect 统一行为抽象

```mermaid
flowchart TD
    B[Card] -->|Composition| A[Effect]
    C[Relic] -->|Composition| A
    D[Enemy] -->|Composition| A
    E[Event] -->|Composition| A
    A -.->|Lookup by EffectType| F[EffectTable]
    F -.->|Bind Handler| A
    A -->|Execute| G["Handler · std::function"]
    G --> H["damage()"]
    G --> I["block()"]
    G ~~~ J["···"]
    G --> K["heal()"]
    H --> L[Character]
    I --> L
    K --> L
    style J fill:none,stroke:none
    subgraph sub1[Objects]
        B
        C
        D
        E
    end
    subgraph sub2[Execution]
        H
        I
        J
        K
        G
    end
    subgraph sub3[Target]
        L
    end
    subgraph sub4[Effect Abstraction]
        A
        F
    end
```

卡牌、遗物、敌人行动和事件选项都可能造成伤害或恢复生命，触发时机和目标选择却不同。[Effect.cpp](core/effect/Effect.cpp) 通过构造函数重载将四类定义转换为统一的效果类型、数值、重复方式和目标类型。例如，事件选项默认以自身为目标，遗物的触发时机由外部判断。

[EffectReg.cpp](core/effect/EffectReg.cpp) 的静态映射表 `effectTable` 以 `EffectType` 为键，保存签名一致的函数对象。以下两行分别摘自 [Effect.h](core/effect/Effect.h) 的成员声明和 `Effect::execute()` 的函数体。

```cpp
std::function<void(Character&, const std::vector<Character*>&, int)> handler;
handler(source, targets, value);
```

构造时通过 `effect::getHandler(type)` 绑定函数，执行时传入来源、目标集合和数值。例如 `POISON` 与 `ALL_POISON` 均映射到 `poison`，由 [Battle::executeEffect()](core/battle/Battle.cpp) 在战斗中确定目标与执行次数。已有行为可通过配置重新组合；引入新的行为语义仍需补充枚举、字符串转换、处理函数及注册项。

### 5.4 MVVM 客户端架构

```mermaid
flowchart TD
    BS[BaseScene] -.->|Inherits| CS["cocos2d::Scene"]

    L[LoginScene] -.->|Inherits| BS
    MM[MainMenuScene] -.->|Inherits| BS
    CH[CharacterSelectScene] -.->|Inherits| BS
    RD[RoomDiscoveryScene] -.->|Inherits| BS

    B[BattleScene] -.->|Inherits| BS
    M[MapScene] -.->|Inherits| BS
    E[EventScene] -.->|Inherits| BS
    R[RewardScene] -.->|Inherits| BS
    RE[ResultScene] -.->|Inherits| BS

    B -->|Uses| BVM[BattleViewModel]
    M -->|Uses| AVM[AdventureViewModel]
    E -->|Uses| AVM
    R -->|Uses| AVM
    RE -->|Uses| AVM
    RE -->|Uses| BVM

    BVM -.->|Inherits| OVM[ObservableViewModel]
    AVM -.->|Inherits| OVM

    LVM[LocalBattleViewModel] -.->|Inherits| BVM
    RVM[RemoteBattleViewModel] -.->|Inherits| BVM

    LVM -->|References| A[Adventure]
    AVM -->|References| A
    RVM -->|References| N[NetworkClient]

    subgraph View[View Layer]
        CS
        BS

        subgraph Menu[Menu Scenes]
            L
            MM
            CH
            RD
        end

        subgraph Gameplay[Gameplay Scenes]
            B
            M
            E
            R
            RE
        end
    end

    subgraph VM[ViewModel Layer]
        OVM
        BVM
        AVM
        LVM
        RVM
    end

    BS -.->|References| GC[GameContext]
    BS -.->|References| SR[SceneRouter]

    subgraph CORE[Core]
        A
    end

    subgraph Network[Network Layer]
        N[NetworkClient]
    end

    subgraph Management[Application Management]
        GC[GameContext]
        SR[SceneRouter]
    end
```

客户端按房间发现职责拆分后的目标架构说明。视图负责输入与绘制，ViewModel 提供操作接口及界面状态，核心对象或服务端提供游戏数据。房间列表查询归入 `GameContext`，远端连接和房间状态由 `RemoteGameSession` 管理，场景导航由 `SceneRouter` 负责。

> **待确认：** 当前 [SceneRouter.h](client/gui/SceneRouter.h) 仍持有 [RoomDiscoveryViewModel](client/viewmodel/RoomDiscoveryViewModel.cpp)，由其处理房间筛选、待处理操作和重连提示等逻辑。图中省略了这一中间对象。拆分完成后需核对上述职责的最终归属及第 5.6 节的轮询路径。

[BaseScene](client/gui/scene/BaseScene.h) 继承 `cocos2d::Scene`，通过 `bind()` 接收上下文和路由器，并声明纯虚函数 `refresh()`。各场景分别实现刷新逻辑。[BattleScene](client/gui/scene/BattleScene.cpp) 通过 [BattleViewModel](client/viewmodel/BattleViewModel.h) 的 `getBattleState()`、`playCard()`、`discardCard()` 和 `endTurn()` 读写战斗。地图、事件和奖励界面则通过 `AdventureViewModel` 操作单机冒险。

界面使用 [PlayerState](client/viewmodel/state/PlayerState.h) 中的 `std::variant<IroncladSpecial, SilentSpecial, MageSpecial, WatcherSpecial>` 保存四种职业专属状态之一，避免要求每个角色同时维护全部职业的展示字段。

### 5.5 GameSession 会话抽象

```mermaid
flowchart TD
    GC[GameContext] -->|Owns · unique_ptr| GS[GameSession]
    GC -->|Composition| DB[GameDatabase]
    GC -->|Composition| NC1["NetworkClient · HTTP"]

    LGS[LocalGameSession] -.->|Inherits| GS
    RGS[RemoteGameSession] -.->|Inherits| GS

    LGS -->|Composition| A[Adventure]
    LGS -->|Composition| AVM[AdventureViewModel]
    LGS -->|Composition| LBVM[LocalBattleViewModel]

    RGS -->|Composition| NC2["NetworkClient · WebSocket"]
    RGS -->|Composition| RBVM[RemoteBattleViewModel]

    AVM -.->|References| A
    LBVM -.->|References| A
    RBVM -.->|References| NC2

    GS -.->|Returns Reference| BVM[BattleViewModel]

    LBVM -.->|Inherits| BVM
    RBVM -.->|Inherits| BVM

    subgraph Local[Local Session]
        LGS
        A
        AVM
        LBVM
    end

    subgraph Remote[Remote Session]
        RGS
        NC2
        RBVM
    end
```

[GameSession.h](client/viewmodel/GameSession.h) 将两种模式的公共接口限定为取得战斗 ViewModel。

```cpp
virtual ~GameSession() = default;
virtual BattleViewModel& getBattleViewModel() = 0;
```

[LocalGameSession](client/viewmodel/LocalGameSession.h) 先构造 `Adventure`，再让冒险与战斗两个 ViewModel 引用同一对象。[RemoteGameSession](client/viewmodel/RemoteGameSession.h) 持有 WebSocket 通信对象和远端战斗 ViewModel。场景通过会话的虚函数取得基类引用，再由战斗接口的虚函数分派至本地结算或网络发送。返回引用不会复制战斗状态的管理对象，其有效期受会话限制。

[GameContext](client/viewmodel/GameContext.h) 管理当前会话，退出游戏时释放会话及其持有的对象。会话所有权的转移见第 6.6 节。

### 5.6 MVVM 状态更新机制（单机与联机）

[ObservableViewModel.h](client/viewmodel/ObservableViewModel.h) 使用单个 `std::function<void()>` 保存外部传入的回调。`setOnChange()` 移入回调，`notifyChange()` 检查并调用它。[SceneRouter.cpp](client/gui/SceneRouter.cpp) 通过捕获 `this` 的 Lambda 将通知绑定到 `run()`。通知只表示状态发生变化，路由器重新判断当前场景，场景再读取所需数据。

**单机出牌**

```mermaid
sequenceDiagram
    actor User

    box rgba(120,100,220,0.12) View Layer
        participant GUI as BattleScene
        participant SR as SceneRouter
    end

    box rgba(40,160,180,0.12) ViewModel Layer
        participant VM as LocalBattleViewModel
        participant AVM as AdventureViewModel
    end

    box rgba(70,180,100,0.12) Shared Core
        participant ADV as Adventure
        participant BAT as Battle
    end

    User->>GUI: Play Card
    GUI->>VM: playCard()
    VM->>ADV: playCard()
    ADV->>BAT: playCard()
    BAT->>BAT: Execute Effects
    BAT-->>ADV: Success
    ADV->>ADV: checkBattleResult()
    ADV-->>VM: Success

    VM->>SR: notifyChange() / Callback

    SR->>AVM: Query Adventure State
    AVM->>ADV: Read State
    ADV-->>AVM: AdventureState
    AVM-->>SR: AdventureState

    SR->>GUI: refresh()
    GUI->>VM: getBattleState()
    VM->>BAT: Read Battle Data
    BAT-->>VM: Game State
    VM->>VM: Build BattleState
    VM-->>GUI: BattleState
    GUI->>GUI: Update GUI
```

[LocalBattleViewModel::playCard()](client/viewmodel/LocalBattleViewModel.cpp) 调用 `Adventure::playCard()`，由 `Battle` 校验并执行。操作成功后，`Adventure` 先检查战斗结果，再由 ViewModel 发出通知。若仍在战斗，界面读取手牌、能量及敌人意图等数据；若战斗已结束，路由器根据冒险状态切换到奖励或结算场景。先判断冒险状态可以避免读取已被释放的战斗对象。

**联机出牌**

```mermaid
sequenceDiagram
    actor User

    box rgba(120,100,220,0.12) View Layer
        participant GUI as BattleScene
        participant SR as SceneRouter
    end

    box rgba(40,160,180,0.12) ViewModel Layer
        participant VM as RemoteBattleViewModel
    end

    box rgba(180,140,60,0.12) Session Management
        participant GC as GameContext
        participant RS as RemoteGameSession
    end

    box rgba(80,120,200,0.12) Network Layer
        participant NC as NetworkClient
    end

    box rgba(70,180,100,0.12) Server
        participant S as Server
        participant B as Battle
    end

    User->>GUI: Play Card
    GUI->>VM: playCard()
    VM->>NC: send(Command)
    NC->>NC: Enqueue Command
    NC-->>VM: Enqueued
    VM->>VM: Set Pending
    VM-->>GUI: Request Queued
    GUI->>GUI: Optimistic UI Update
    Note right of GUI: Hide Card / Lock Input

    NC->>S: WebSocket Command
    S->>B: playCard()
    B->>B: Execute Effects
    B-->>S: Success
    S->>S: Serialize State
    S->>NC: Broadcast State
    S->>NC: Battle ACK
    NC->>NC: Enqueue Messages

    SR->>GC: Periodic Polling
    GC->>RS: update()
    RS->>NC: getMessage()
    NC-->>RS: Messages
    RS->>RS: Deserialize State
    RS->>VM: updateState() / clearPending()

    VM->>SR: notifyChange() / Callback
    SR->>GUI: refresh()
    GUI->>VM: getBattleState()
    VM-->>GUI: BattleState
    GUI->>GUI: Update GUI
```

1. [RemoteBattleViewModel.cpp](client/viewmodel/RemoteBattleViewModel.cpp) 将牌序号和目标序号编码为 `play_card` 命令。发送成功后设置 `pending`，战斗界面暂时隐藏该牌并锁定输入，此时尚未确认出牌有效。
2. 服务端处理有效操作后广播 `state`，拒绝时向发起方返回失败状态。两种情况均向发起方发送 `battle_ack`。状态消息更新战斗数据，确认消息解除等待，二者职责不同。
3. [RemoteGameSession.cpp](client/viewmodel/RemoteGameSession.cpp) 在 `update()` 中取出消息，忽略版本号不高于 `lastRevision` 的状态，通过 [StateParser.cpp](client/viewmodel/state/StateParser.cpp) 还原战斗数据。`updateState()` 与 `clearPending()` 均可触发刷新。

> **图与源码的差异（待确认）：** 图中发送端标为入队，当前 `NetworkClient::send()` 直接返回 `ws->send(message)` 的结果，仅接收侧显式缓存消息。图中轮询由路由器进入 `GameContext`，当前调度器每 0.05 秒调用一次 `RoomDiscoveryViewModel::pollRemote()`，再由它调用 `context.update()`。

### 5.7 服务端架构

```mermaid
flowchart TD
    HTTP[HTTPServer] -->|Composition| H["httplib::Server"]
    HTTP -->|Composition| SM[SessionManager]
    HTTP -->|Composition| RM[RoomManager]
    HTTP -.->|References| UR[UserRepository]
    HTTP -.->|Uses| AUTH["auth Namespace"]

    SM -.->|References| WS["httplib::ws::WebSocket"]

    RM -->|Composition| ROOM[Room]
    RM -.->|References| GDB[GameDatabase]

    ROOM -->|Owns| PLAYER[Player]
    ROOM -->|Owns| BATTLE[Battle]
    ROOM -.->|References| GDB

    BATTLE -.->|References| PLAYER

    UR -.->|References| DB[Database]
    UR -.->|Returns| USER[User]
    DB -->|Composition| SQL["SQLite::Database"]

    subgraph Communication[Communication Layer]
        HTTP
        H
        SM
        WS
    end

    subgraph RoomManagement[Room Management]
        RM
        ROOM
    end

    subgraph Persistence[Authentication and Persistence]
        AUTH
        UR
        USER
        DB
        SQL
    end

    subgraph Core[Shared Core]
        GDB
        PLAYER
        BATTLE
    end
```

[服务端入口](server/main.cpp) 依次构造游戏数据库、SQLite 数据库、用户仓库和 HTTP 服务。服务端将长连接、房间与用户数据分开管理，使连接更换后仍能按用户身份定位房间。

| 模块 | 职责与协作方式 |
| :--- | :--- |
| [HTTPServer](server/http/HttpServer.cpp) 与 [SessionManager](server/http/SessionManager.cpp) | 处理注册、登录、登出与房间查询。WebSocket 建连后读取首条消息中的令牌，查得用户后登记连接，后续命令使用该连接对应的用户 ID。 |
| [RoomManager](server/room/RoomManager.cpp) | 管理房间、玩家所属房间及在线集合，协调加入、离开、暂停和恢复，将房间状态序列化供通信层发送。 |
| [Room](server/room/Room.cpp) | 持有玩家和战斗实例。第二名玩家加入后加载编号为 4 的首领遭遇，将用户 ID 转换为战斗中的玩家下标后调用核心接口。 |
| [UserRepository](server/database/UserRepository.cpp) 与 [Database](server/database/Database.cpp) | 封装用户和令牌的数据库访问。房间与战斗留在服务端进程内存中，重启后无法通过用户表还原战局。 |

### 5.8 数据驱动设计

```mermaid
flowchart LR
    JSON["JSON Files"] -->|Deserialize| LOAD["loadData&lt;DefinitionType&gt;()"]

    LOAD -->|Store by ID| DB

    subgraph DB["GameDatabase · Static Definitions"]
        CD[CardDefinition]
        ED[EnemyDefinition]
        PD[PlayerDefinition]
        RD[RelicDefinition]
        EVD[EventDefinition]
        MD[MapDefinition]
        ECD[EncounterDefinition]
    end

    CD -->|Construct| C[CardInstance]
    ED -->|Construct| E[Enemy]
    PD -->|Construct| P["Player Derivatives"]
    RD -->|Construct| R[RelicInstance]
    EVD -->|Construct| EV[Event]
    MD -->|Construct| M[MapNode]
    ECD -->|Construct| EC[Encounter]

    subgraph Runtime[Runtime Objects]
        C
        E
        P
        R
        EV
        M
        EC
    end
```

**静态定义与运行时实例。** [GameDatabase](core/data/GameDatabase.cpp) 从 [JSON 配置目录](assets/data/) 读取卡牌、敌人、玩家、遗物、事件、地图和遭遇七类数据。每个文件中的数组按对应的 [Definition 类型](core/data/)反序列化，再以整数 ID 存入各自的索引表。同类定义出现重复 ID 时，后项会覆盖前项。加载流程的模板实现见第 6.3 节。

以卡牌为例，[CardInstance](core/card/Card.cpp) 从 `CardDefinition` 读取费用等初始属性，依次将效果定义构造成 `Effect`，并根据 `effect_index` 判断是否存在升级方案。升级时只修改该实例指定效果的数值、名称、描述和升级标记。同一 ID 的两张牌可以分别处于已升级和未升级状态。调整现有效果的基础数值只需修改配置，新增效果行为仍需按第 5.3 节扩展实现。

## 6. 程序设计范式与 C++ 语言特性

| C++ 语言或标准库特性 | 源码中的应用 | 解决的设计问题 |
| :--- | :--- | :--- |
| 函数分解、条件分支与提前返回 | `Battle::endTurn()` 分阶段推进回合。 | 避免玩家尚未全部结束回合或胜负已定时继续执行后续阶段。 |
| 组合、继承与虚函数 | 具体会话持有的战斗 ViewModel 通过基类引用提供给场景。 | 单机和联机共享出牌接口，分别处理本地结算与远端请求。 |
| 函数模板与成员函数模板 | `loadData<DefinitionType>()`、`showScene<T>()` | 将类型差异与固定的加载、切换步骤分离。 |
| 函数对象与 Lambda | `Effect` 保存处理函数，`ObservableViewModel` 保存通知回调。 | 调用方无需依赖具体效果实现或界面类。 |
| STL 容器、迭代器与算法 | `std::transform` 将牌组元素转换为 `CardState`。 | 集中定义对象到界面数据的映射，避免场景重复遍历牌组。 |
| 智能指针、移动语义与 RAII | `std::unique_ptr` 管理会话，`std::lock_guard` 管理消息队列的锁。 | 明确资源的持有者和释放时机，覆盖提前返回路径。 |
| 可选值、变体与异常处理 | `std::optional` 表示结果缺失，`std::variant` 区分职业状态，远端会话捕获解析异常。 | 区分合法的不同状态、无返回值和无效的网络消息。 |

### 6.1 过程式编程与流程控制

[Battle::endTurn()](core/battle/Battle.cpp) 先检查战斗是否仍在进行，再检查玩家的存活状态、结束标记和待弃牌数。若仍有存活队友未结束回合，函数设置当前玩家的结束标记后返回成功。只有最后一名存活玩家结束回合才依次调用 `enemyTurn()`、`roundEnd()` 和 `roundBegin()`。前两个阶段结束后均检查胜负，使第 4.3 节中的结算顺序可以直接从调用流程追踪。

[回放器](test/ReplayTest.cpp) 同样按顺序处理输入，利用 `pendingResult` 记录上一条战斗指令是否仍需核对结果，避免把一条操作的预期值误用于下一条操作。

### 6.2 面向对象编程与运行时多态

组合决定对象由谁管理，虚接口决定调用哪一种实现。第 5.2 节中的 `Battle` 只引用玩家，因而能同时服务于 `Adventure` 和 `Room`。玩家的牌组由 `Player` 封装，外部通过 `getMasterDeck() const` 取得常量引用，读取牌组无需复制，也不能通过该引用修改牌组。

[本地](client/viewmodel/LocalBattleViewModel.h)和[远端](client/viewmodel/RemoteBattleViewModel.h)战斗 ViewModel 用 `override` 实现同一组纯虚函数，签名不匹配时编译器可直接报错。场景经 `GameSession::getBattleViewModel()` 取得基类引用后，调用 `playCard()` 时由对象的实际类型选择实现。需要访问模式专属接口时，`GameContext::update()` 利用 RTTI 和指针形式的 `dynamic_cast` 识别远端会话，转换失败即跳过更新。

### 6.3 泛型编程与模板复用

**统一加载七类定义。** [GameDatabase.cpp](core/data/GameDatabase.cpp) 在文件作用域定义 `loadData<DefinitionType>()` 函数模板。构造函数传入文件路径、数组键名和目标容器，编译器由 `std::unordered_map<int, DefinitionType>` 推导元素类型。七类定义共用以下循环。

```cpp
for (auto item : data.at(key)) {
    definitions[item.at("id").get<int>()] = item.get<DefinitionType>();
}
```

模板将文件读取、数组遍历和 ID 索引集中在一处，具体字段的转换交给 `item.get<DefinitionType>()`。查询接口 `getCardDefinition(int id) const` 返回常量引用，使多个实例能读取同一份静态定义。

**复用场景切换流程。** [SceneRouter::showScene<T>()](client/gui/SceneRouter.cpp) 是成员函数模板。若 `dynamic_cast<T*>(current)` 成功，则直接刷新当前场景；否则调用 `T::create()`、`bind()` 和 `refresh()`，再根据是否已有场景选择首次运行或替换。场景类型在编译时确定，当前场景能否复用在运行时判断。

### 6.4 函数式编程思想与回调

第 5.3 节的 `Effect` 和第 5.6 节的 `ObservableViewModel` 都将函数作为值保存，但绑定时机不同。前者在构造时按效果类型查表，后者通过 `setOnChange(std::function<void()> callback)` 接收路由器传入的函数对象。路由器传入 `[this]() { run(); }`，ViewModel 只需在状态改变时调用它。回调捕获的是路由器指针，调用时路由器必须仍然有效。

这两处利用了函数可传递、保存和延后调用的特性。战斗效果会改变角色状态，回调也会触发场景刷新，项目只在行为组织和数据转换中采用部分函数式编程思想。

### 6.5 STL 容器、泛型算法与 Lambda 表达式

**从游戏对象生成界面状态。** [AdventureViewModel::getDeck()](client/viewmodel/AdventureViewModel.h) 将转换函数传给 `std::transform`，以迭代器指定输入范围，通过 `std::back_inserter` 逐项追加结果。

```cpp
std::transform(
    adventure.getPlayer().getMasterDeck().begin(),
    adventure.getPlayer().getMasterDeck().end(),
    std::back_inserter(cards),
    [](const auto& card) {
        return CardState(card);
    }
);
```

泛型 Lambda 以常量引用读取牌组元素。转换地图时，`[current, &available]` 按值保存当前节点编号，按引用读取本次遍历的可达集合，用 `std::find` 判断节点能否选择；转换奖励时，`[this]` 使函数能通过成员 `database` 将卡牌 ID 转为展示数据。上述转换均在调用期间完成，界面无需自行遍历核心对象。

### 6.6 现代 C++ 资源管理与拷贝控制

**会话所有权。** [GameContext.h](client/viewmodel/GameContext.h) 以 `std::unique_ptr<GameSession>` 独占当前会话。`startRemoteGame()` 先在局部创建远端会话，连接步骤成功后才移交所有权。

```cpp
if (!remoteSession->connect(wsURL, token)) {
    return false;
}
session = std::move(remoteSession);
```

失败返回时局部智能指针自动释放对象；退出游戏时 `session.reset()` 通过虚析构函数释放具体会话。`GameContext` 和 `LocalGameSession` 用 `= delete` 禁止拷贝构造和拷贝赋值，避免复制管理对象后内部引用仍指向原会话。

**互斥锁与线程生命周期。** [NetworkClient.cpp](client/network/NetworkClient.cpp) 在接收线程写入消息，在轮询时批量取走消息。`getMessage()` 的关键操作如下。

```cpp
std::lock_guard<std::mutex> lock(mut);
auto result = std::move(messages);
messages.clear();
return result;
```

锁对象利用 RAII 在离开作用域时自动解锁，消息解析在锁外完成。析构时 `disconnect()` 关闭连接并等待接收线程结束。

### 6.7 状态表示与异常处理

当某项数据可以缺失时，`std::optional` 允许调用方显式检查其存在性。例如 [Mage::generateMark()](core/player/Mage.cpp) 在印记队列未满时返回 `std::nullopt`，队列已满时返回被挤出的最早印记，调用方据此决定是否结算溢出效果。第 5.4 节中的 `std::variant` 则用于表示互斥的职业状态，访问前需区分具体类型。

[NetworkClient::post()](client/network/NetworkClient.cpp) 在请求失败或捕获响应正文的 JSON 解析异常后返回 `std::nullopt`，调用方可据此提示连接失败。[RemoteGameSession::update()](client/viewmodel/RemoteGameSession.cpp) 在处理连续的状态消息时捕获 `nlohmann::json::exception` 和 `std::invalid_argument`，例如收到未知房间状态时会记录错误、断开连接并停止本批消息的处理。

## 7. 项目构建与软件交付

### 7.1 构建步骤

顶层 [CMakeLists.txt](CMakeLists.txt) 分别通过 `BUILD_CLIENT`、`BUILD_SERVER`、`BUILD_CLI` 和 `BUILD_TESTS` 控制目标。[CMakePresets.json](CMakePresets.json) 指定生成器、工具链和目标架构，[vcpkg.json](vcpkg.json) 声明依赖。顶层工程要求 CMake 3.20，读取版本 3 的预设文件需 CMake 3.21 或更高版本。

以 Apple Silicon 上的核心层开发为例，在仓库根目录执行以下命令。该预设关闭图形客户端。

```bash
git submodule update --init --recursive
./third_party/vcpkg/bootstrap-vcpkg.sh -disableMetrics
cmake --preset macos
cmake --build build/macos --target game_cli game_test
```

构建图形客户端还需准备 Cocos2d-x 预编译依赖，可使用 [Python 3 下载脚本](scripts/download-deps-py3.py)，并根据目标平台核对[引擎补丁](patches/cocos2d-x/)。Windows 需使用面向 x86 的 MSVC 开发环境及 vcpkg 的 `bootstrap-vcpkg.bat`。不同预设的构建目录相互独立。

### 7.2 平台适配与分发

| 平台与预设 | 构建或打包入口 | 本地交付物核查 |
| :--- | :--- | :--- |
| Windows · `windows` | Ninja 构建 `game_client`，配置阶段检查 32 位目标。 | 本地 `scripts/windows.iss` 为空，未见 Windows 安装包。 |
| macOS · `macos-x64` | [DMG 脚本](scripts/macos-dmg.sh) | 已见 `dist/Slay-the-Summit-macOS-x64.dmg`，签名、公证及安装验证待确认。 |
| iOS · `ios` | [iOS 打包脚本](scripts/package-ios.sh) 的 `--archive` 选项 | 已见 `dist/ios/SlayTheSummit.xcarchive`，仍需核实签名导出及真机安装。 |
| Android · `android` | [Android 打包脚本](scripts/package-android.sh) 调用 Gradle 的 `assembleDebug`。 | 已见 `dist/android/SlayTheSummit.apk`，为调试包。 |
| Linux · `linux` | [GitHub Actions](.github/workflows/ci.yml) 在推送至 `main` 或手动触发时构建 `game_server`。 | 工作流打包并上传 `game-server-linux-x64.tar.gz`，关闭客户端、CLI 与测试目标。 |

表中产物以开发目录为核查范围。文件存在仅能说明已有相应格式的产物，各平台安装、运行及跨端联机结果需结合发布版本和设备记录确认。

### 7.3 公网服务接入

[客户端配置](client/viewmodel/GameContext.h) 使用第 3.4 节所列 HTTPS 和 WSS 地址，[网络层](client/network/NetworkClient.cpp) 为两种连接配置 CA 证书包 `assets/certs/cacert.pem`。该文件在本地存在，但受 `.gitignore` 的 `*.pem` 规则排除，打包前需确认已随资源提供。服务端监听 `127.0.0.1:8080`。按既有部署说明，Nginx 负责公网 TLS 接入及 WebSocket 转发。线上代理配置、证书有效性与当前服务可达性需在部署环境核实。

工作流压缩包仅包含服务端可执行文件。部署时还需保证运行目录能读取 `assets/data/`，并具备创建或更新 `test.db` 和写入日志的权限。工作流未包含自动部署步骤。

## 8. 软件测试与质量保障

### 8.1 测试范围与记录

```mermaid
flowchart TD
    H["Human Testing · 50 Games"] --> CLI[CLI Game]
    AI["DeepSeek-Flash-1017 · 192 Games"] --> CLI

    CLI <--> CORE[Shared Core]

    CLI -->|Record| LOG["Replay Logs"]

    LOG -.-> SEED[Random Seed]
    LOG -.-> CMD[Action Sequence]
    LOG -.-> EXP[Expected Results]

    LOG -->|50 Manual Games| GTEST["GoogleTest · ReplayTest"]
    LOG -->|192 AI Games| ARCHIVE[AI Replay Archive]

    GTEST -->|Replay and Assert| CORE

    subgraph Environment[Reproduction Environment]
        MSVC[Windows / MSVC]
    end

    MSVC -.->|Consistent Random Sequence| GTEST
```

| 工程实践 | 已核实内容 | 证据及结果边界 |
| :--- | :--- | :--- |
| CLI 人工测试 | [game_cli](cli/main.cpp) 接收日志文件名，记录种子、职业、路线、操作及预期值。 | [人工日志](test/replay/)共 50 局，终局记录为 27 胜、23 负。 |
| GoogleTest 参数化回放 | [ReplayTest.cpp](test/ReplayTest.cpp) 的 `ManualReplay` 使用 `testing::Range(1, 51)`，对应 `test001.txt` 至 `test050.txt`。 | [测试配置](test/CMakeLists.txt) 使用 `gtest_discover_tests`。源码注册 50 例，当前版本通过数待核实。 |
| DeepSeek-Flash-1017 辅助探索 | [独立归档](test/replay/ai/README.md)收录 192 局完整记录，终局为 164 胜、28 负。 | [逐局索引](test/replay/ai/index.csv)保留来源及修正数。当前参数化测试不读取 `ai/` 子目录。 |
| ASan 与 UBSan | 分别用于检查越界、释放后访问等内存错误及未定义行为。 | 未找到足以核实本版本执行情况的构建参数和运行报告，检查范围与结果待确认。 |

表中胜负取自日志终局断言，不能据此判断测试是否通过。AI 归档说明另列出 8 局未收录记录和 9 处经人工复核修正的预期值。修正时保留了操作序列。只有为该目录单独注册测试并取得通过记录后，才可将相应用例计入自动化回放结果。

### 8.2 确定性回放与复现条件

回放器先读取种子和角色编号，在创建数据库与冒险前重新设置 [随机数引擎](core/utils/Random.h)。以 [test001.txt](test/replay/test001.txt) 开头为例。

```text
seed 2883
player 1
node 1
play 0 0
# result 1
```

`node` 要求当前处于地图状态且节点可达，`play` 后的 `# result 1` 要求出牌成功。回放器还按日志检查生命值、能量、手牌数、牌组大小等，最后检查是否存在终局断言和未匹配的操作结果。`SCOPED_TRACE` 为失败信息附加文件名、行号及原始指令。

固定种子可复现 `std::mt19937` 的引擎序列。[地图生成](core/adventure/Adventure.cpp) 使用 `std::uniform_int_distribution` 和 `std::shuffle`，[玩家牌堆](core/entity/Player.cpp) 也使用 `std::shuffle`。不同标准库对分布映射与洗牌的实现可能不同，消耗的随机数数量也可能变化。复现原日志应优先使用录制时的 Windows/MSVC 标准库版本，并保持规则、配置和随机调用顺序一致。

**历史日志的兼容性待确认。** 人工日志提交 `453adc9`、`a84b037` 早于随机地图改动 `ffcfe1b`。当前回放器使用双参数构造，按 [Adventure.h](core/adventure/Adventure.h) 的默认值启用随机地图。新生成的节点编号和洗牌前的引擎状态均可能与录制时不同。即使采用相同 MSVC 环境，也需先核对录制版本和地图模式。

### 8.3 复核方法

在仓库根目录使用 x86 MSVC 开发环境，完成 vcpkg 初始化后，可仅构建回放目标。先列出用例，再运行人工回放并保留输出。

```powershell
cmake --preset windows -DBUILD_CLIENT=OFF -DBUILD_SERVER=OFF -DBUILD_CLI=OFF -DBUILD_TESTS=ON
cmake --build build/windows --target game_test
ctest --test-dir build/windows -N -R ManualReplay
ctest --test-dir build/windows -R ManualReplay --output-on-failure --no-tests=error
```

本报告对两组文件的编号、种子与职业字段、终局记录进行了静态核对，未在原 MSVC 环境重跑。单机回放未覆盖 GUI 拖放、网络断线及跨平台安装。联机验收应分别记录有效出牌、请求被拒、单方重连和双方离线后的界面与房间状态。

## 9. 团队协作与开发过程

团队以[游戏策划案](docs/game-design.md)约定角色、卡牌、事件及联机规则，以核心接口和界面状态结构衔接规则实现与场景开发。[协作规范](CONTRIBUTING.md)约定分支开发、提交和合并请求流程，具体职责见第 2 章。

从合并记录可追踪功能的演进。PR #58、#59 分批引入人工回放日志；PR #89 引入房间发现界面与相关逻辑，PR #91 修正联机战斗和退出房间问题；PR #93 单独归档 AI 对局，PR #94 补充重连提示及全员离线后的房间清理。功能变更和测试资料分别提交，便于按版本追溯规则与日志之间的差异。

## 10. AI 辅助开发说明

以下按[仓库 AI 使用记录](docs/ai-records/)、源码注释及回放归档区分生成内容、人工决策与验证范围。

| 环节 | AI 生成或辅助内容 | 人工设计、修改与验证 |
| :--- | :--- | :--- |
| 游戏策划 | Kimi 起草策划案、绘制第一章地图示意图，协助修订职业、敌人、遗物和事件；Antigravity（Gemini）核查规则矛盾。 | 团队评审后调整为五层冒险和双人直接挑战首领，逐节核对策划内容。策划图与本报告中由人工设计、核对的系统架构图用途不同。见 AI-003、005 至 008。 |
| 构建与工具 | ChatGPT 辅助生成 CMake、vcpkg 配置并移植依赖下载脚本。 | 团队按平台调整构建配置。[AI-001](docs/ai-records/001-cmake-vcpkg.md) 与 [AI-002](docs/ai-records/002-python3-migration.md) 记录了 macOS 联合构建及依赖下载验证。 |
| 卡面资源 | ChatGPT 根据卡牌设定与参考素材生成牌面插图。 | [AI-004](docs/ai-records/004-card%20face-assets.md) 记录了 PNG 保存情况，实际显示效果当时尚待验证。当前目录为 [card_face](assets/card_face/)。 |
| 客户端与测试代码 | 源码注释标明 ChatGPT 生成了部分登录与登出逻辑、远端消息处理及初版回放测试。 | [GameContext.h](client/viewmodel/GameContext.h) 和 [RemoteGameSession.cpp](client/viewmodel/RemoteGameSession.cpp) 注明相关代码经人工核验后采用。回放测试的执行结果按第 8 章单独核实。 |
| 探索性测试 | DeepSeek-Flash-1017 通过 CLI 进行单人冒险并给出预期值。 | 人工复核疑点，修正错误预期，保留原记录来源与修正对照。 |
| 技术报告 | Codex 辅助整理第 4 至 12 章，按原文嵌入 Mermaid 图并静态核对源码与日志。 | 前三章沿用原稿，目标架构与当前实现的差异、交付凭据和测试结果仍需团队复核。 |

## 11. 项目总结与不足

项目将战斗结算集中在核心层，以会话和战斗 ViewModel 隔离本地调用与远程请求。两种模式复用了战斗规则和界面，同时保留各自的状态来源。接入联机模式后，同一出牌接口的成功返回具有不同含义，界面必须区分本地结算完成、网络发送成功和服务端确认。

后续工作可按以下顺序开展。

1. **核对房间发现拆分。** 明确房间筛选、重连提示与轮询的归属，验证拒绝请求、断线和退出房间后的场景切换，再核对第 5 章图示。
2. **补全回放环境信息。** 在日志中记录规则版本、配置版本、地图模式及标准库版本，分组维护历史用例与随机地图用例。面向玩家的复盘仍需单独设计入口和操作展示。
3. **完善交付验证。** 保存各平台安装、启动、跨端联机及内存检查记录。当前重连依赖服务端内存中的房间，若需支持进程重启后恢复，还需保存战局快照并验证恢复一致性。

## 12. 参考资料与资源声明

### 12.1 设计与技术资料

- 玩法参考 [Slay the Spire（杀戮尖塔）](https://www.megacrit.com/)，项目规则演进见[游戏策划案](docs/game-design.md)。本文按当前源码说明已实现功能。
- 构建与引擎资料见 [Cocos2d-x](https://github.com/cocos2d/cocos2d-x)、[CMake Presets](https://cmake.org/cmake/help/latest/manual/cmake-presets.7.html) 和 [vcpkg](https://learn.microsoft.com/vcpkg/)。
- 数据、通信及测试资料见 [nlohmann/json](https://json.nlohmann.me/)、[cpp-httplib](https://github.com/yhirose/cpp-httplib)、[SQLiteCpp](https://github.com/SRombauts/SQLiteCpp) 和 [GoogleTest 参数化测试](https://google.github.io/googletest/advanced.html#value-parameterized-tests)。

### 12.2 资源来源与授权范围

[角色与敌人素材](assets/player_and_enemy/README.md)附有[许可文本](assets/player_and_enemy/LICENSE.txt)。[按钮素材](assets/UI/button/License.txt)、[像素背景](assets/background/1-pixel-parallax-world-v1.0/LICENSE.txt)和[奇幻背景](assets/background/Fantasy_VN_Backgrounds_PNG_v1.0/Fantasy_VN_Backgrounds_PNG/LICENSE.txt)也分别附有 CC0 说明。上述声明限于对应素材包。AI 辅助生成的卡面见第 10 章。

音乐、音效及其他未逐项匹配许可文件的素材，仍需核对作者、原始来源、署名要求和再分发条件。第三方库及引擎补丁涉及的原始代码遵循各自许可，发布时需一并核查随包声明。
