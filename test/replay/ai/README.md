# DeepSeek 单人冒险对战记录

按职业和原局号排序，沿用上级目录的 `testNNN.txt` 格式。[逐局索引](index.csv) 列出源文件、种子、职业、路线、胜负、战斗操作数、断言数和修正数。胜负取自原日志的终局断言。

| 职业（player） | 文件编号 | 局数 | 胜 | 负 |
| --- | --- | ---: | ---: | ---: |
| 铁甲战士（1） | 001–045 | 45 | 43 | 2 |
| 静默猎手（2） | 046–093 | 48 | 47 | 1 |
| 魔法师（3） | 094–143 | 50 | 41 | 9 |
| 观者（4） | 144–192 | 49 | 33 | 16 |
| 合计 | 001–192 | 192 | 164 | 28 |

## 完整性核对

按每个职业原编号 001–050 核对。铁甲战士 046 手动退出，047–050 缺文件。静默猎手 024 仅记录到首次出牌，025 缺文件。观者 019 虽在台账中记为负，但日志在首领战中止，缺少终局断言。以上 8 局未收录，也没有补写操作或胜负。

同一局有多次尝试时，仅收录带完整终局的版本。静默猎手 027、029、033、041 分别采用 v7、v3、v4、041b，028 采用原编号文件。排除探针、冒烟测试及中断的重试记录。

192 局的职业与种子组合互不重复。逐局核对了文件头、五个节点的顺序、奖励或事件选项、10,050 组战斗操作与结果，以及 2,002 条断言（含每局唯一的胜负断言）。部分日志在终局后另有牌组大小断言，已保留。操作返回 0 的记录也原样保留。

抽牌序列依赖 MSVC 标准库随机实现，复现请使用 Windows/MSVC 环境。[ReplayTest.cpp](../../ReplayTest.cpp) 将本目录的 192 局注册为 `AIReplay`，与上级目录的 50 局 `ManualReplay` 一同使用固定地图回放。

## 断言修正

经人工复核，DeepSeek 报告的疑点均为其自身判断错误。下表记录原日志中带有 `# FAIL: actual` 的全部 9 处修正。整理版采用紧随断言记录的实际值，移除回放器不接受的失败标记，保留所有游戏操作。行号按原文件计算。

| 整理版 | 原文件及行号 | 断言 | 原预期 | 实际值 |
| --- | --- | --- | ---: | ---: |
| [test069.txt](test069.txt) | ai_silent_026.txt L81 | `expect energy` | 1 | 2 |
| [test070.txt](test070.txt) | ai_silent_027_v7.txt L6 | `expect enemy_hp 0` | 10 | 16 |
| [test070.txt](test070.txt) | ai_silent_027_v7.txt L189 | `expect energy` | 1 | 0 |
| [test120.txt](test120.txt) | ai_mage_027.txt L29 | `expect enemy_hp 0` | 1 | 9 |
| [test122.txt](test122.txt) | ai_mage_029.txt L97 | `expect player_hp` | 37 | 21 |
| [test126.txt](test126.txt) | ai_mage_033.txt L65 | `expect player_hp` | 42 | 38 |
| [test166.txt](test166.txt) | ai_watcher_024.txt L137 | `expect enemy_hp 0` | 1 | 63 |
| [test167.txt](test167.txt) | ai_watcher_025.txt L84 | `expect energy` | 1 | 0 |
| [test168.txt](test168.txt) | ai_watcher_026.txt L97 | `expect enemy_hp 0` | 1 | 26 |
