# Slay the Summit（迷雾尖塔）课程项目技术报告

《程序设计范式》期末项目 · [返回项目主页](../README.md) · [构建与运行](../README.md#构建与运行)

## 1. 项目简介

**Slay the Summit（迷雾尖塔）** 是《程序设计范式》课程期末项目，选题为《联机卡组构筑冒险》。游戏以《杀戮尖塔》为设计参考，使用 C++17 和 Cocos2d-x 4.0 开发。玩家可在单人冒险中探索随机路线、构筑牌组，也可与另一名玩家合作挑战首领。两种模式共享战斗规则，分别由本地客户端和独立服务端推进战斗。

## 2. 团队成员与分工

| 团队成员 | 主要职责 | 综合贡献比例 |
| :--| :--| :--: |
| 黄晨轩 | 核心层架构与主要逻辑、ViewModel、GUI 基础框架、服务端开发与部署、三平台适配与构建、集成与测试 | 50% |
| 别尔得·木赛 | 游戏策划与机制设计、部分核心逻辑、非战斗界面设计与实现 | 25% |
| 金垚 | 美术与音乐资源选取、整理及配置、部分核心逻辑、战斗界面设计与实现 | 25% |

## 3. 开发与运行环境

客户端支持 Windows、iOS 和 macOS。主要开发机为 MacBook Pro（Apple M2 Pro，macOS），使用 Visual Studio Code 和 Xcode。[CMake Presets](../CMakePresets.json) 分离各平台构建目录及工具链。顶层 CMakeLists.txt 声明的最低版本为 3.20。使用仓库的第 3 版预设文件和配套脚本需 CMake 3.21 或更高版本。

| 目标与预设 | 编译器与构建工具 | vcpkg Triplet| 目标运行环境 |
| :-- | :-- | :-- | :-- |
| Windows · `windows` | MSVC、Ninja | `x86-windows` | 支持 x86 应用的 Windows，GTest 回放测试 |
| macOS · `macos-x64` | Apple Clang、Ninja | `x64-osx` | macOS 14.0 起，Apple Silicon 依赖 Rosetta 2 |
| 核心开发 · `macos` | Apple Clang、Ninja | `arm64-osx` | Apple Silicon 原生运行 |
| iOS · `ios` | Apple Clang、Xcode | `arm64-ios` | iOS 17.0 及以上 |
| Linux 服务端 · `linux` | GCC、Ninja | `x64-linux` | Linux x86_64 |

桌面客户端的目标架构受 Cocos2d-x 预编译依赖限制。按 [Apple 公告](https://developer.apple.com/cn/news/?id=w5ngl9k2)，macOS 27 是最后提供通用 Rosetta 支持的版本。

Cocos2d-x 和 vcpkg 通过 Git 子模块管理，其他主要依赖由 [vcpkg 清单](../vcpkg.json)管理。下表列出本地 `macos-x64` 构建目录中的版本，其他平台以实际解析结果为准。

| 用途 | 依赖与版本 |
| :-- | :--- |
| 数据解析与网络通信 | nlohmann/json 3.12.0、cpp-httplib 0.67.0、OpenSSL 3.6.5 |
| 用户数据持久化 | SQLiteCpp 3.3.3、SQLite 3.54.1（间接依赖） |
| 日志与格式化 | spdlog 1.17.0、fmt 12.2.1（间接依赖） |
| 自动化测试 | GoogleTest 1.18.0 |

## 4. 游戏功能与使用说明

### 4.1 单人冒险

登录或选择游客模式，在主菜单进入“单人冒险”。[四种可玩角色](../assets/data/players.json)为铁甲战士、静默猎手、魔法师和观者，各有初始牌组与专属机制。游戏配置包含 [31 种卡牌](../assets/data/cards.json)和 [7 种遗物](../assets/data/relics.json)，按唯一 ID 统计。

[冒险地图](../core/adventure/Adventure.cpp)随机生成五层路线，前段分支最终汇合至篝火和首领。玩家选择可达节点，参与战斗或处理事件。战斗中根据敌人意图和能量将手牌拖至合法目标，有弃牌要求时先拖至弃牌堆。普通战和精英战获胜后可选一张奖励牌或跳过，精英战另有随机遗物。击败首领即通关，死亡或主动退出战斗会结束本局。

### 4.2 双人联机

游客可浏览[联机大厅](../client/gui/scene/RoomDiscoveryScene.cpp)，创建和加入房间需登录。双方选定角色后，一人建房，另一人刷新列表或按房间号筛选。列表仅显示成员均在线的等待中房间。第二人加入后直接开始首领战，双方分别管理手牌与能量，所有存活玩家结束回合后敌方行动。

一方掉线时战斗暂停，使用原账号重新进入大厅可按提示返回。全员在线后战斗恢复，双方均离线时[服务端](../server/room/RoomManager.cpp)删除房间。

### 4.3 核心战斗与效果结算规则

- **伤害与护盾。** [攻击效果](../core/effect/CharacterEffects.cpp)先叠加力量，再计算虚弱与姿态修正。[受击方](../core/entity/Character.cpp)结算易伤后向下取整，伤害最低为零，先扣护盾再扣生命。双方分别在己方行动阶段开始时清空护盾。
- **中毒。** 回合末按当前层数直接扣除生命，再减一层。消耗中毒造成的攻击则清空层数后按攻击规则结算。
- **多个遗物。** [Battle](../core/battle/Battle.cpp) 按持有顺序遍历遗物，按[配置顺序](../core/relic/Relic.cpp)执行符合触发时机的效果。敌方行动结束后先触发未出攻击牌的遗物，再依次结算玩家和敌人的中毒。胜负确定后停止普通效果，单人胜利遗物另行结算。

## 5. 系统架构与程序设计

本章先说明单机与联机的状态归属，再依次介绍 Core 的对象与效果、Client 的 MVVM 与会话、Server 的连接与房间，最后说明各模块共用的数据定义。

### 5.1 系统总体架构

```mermaid
flowchart TD
    A[GUI/Cocos2d-x] --> |Action| B[ViewModel]
    C[ObservableObject] --> |Notification| A
    B -.-> |Inherits| C
    B <--> |Action/ State| D[SinglePlayer]
    B <--> |Action/ State| E[RemoteGameSession]
    A --> |Room Action| E
    E -.-> |Inherits| C
    D <--> |Adventure State/ Data| F[Core]
    E <--> |WebSocket| G[Server]
    A --> GC[GameContext]
    GC <--> |HTTP| G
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
        GC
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

单机冒险和双人联机的主要区别在于谁维护对局状态。单机由客户端推进冒险，联机由服务端统一裁定战斗结果。两者共用[核心库](../core/CMakeLists.txt)，使出牌、回合与胜负规则独立于图形界面和网络协议。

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

核心层按游戏进程划分对象职责。[Adventure](../core/adventure/Adventure.h) 组合地图、玩家、战斗与事件，管理贯穿整局的冒险进度。[Battle](../core/battle/Battle.h) 管理单场敌人和回合结算，只引用参战玩家。这样的组合关系既能保留跨战斗的角色成长，也允许联机房间复用战斗逻辑而无需创建完整冒险。

[Character](../core/entity/Character.h) 封装玩家与敌人共有的生命、护盾和状态规则。[Player](../core/entity/Player.h) 在此基础上管理牌组与遗物，各职业通过继承和多态扩展专属行为。例如，静默猎手的施毒加成与观者的姿态修正由各自的角色类负责，通用效果可以沿用相同的角色接口。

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

卡牌、遗物、敌人行动和事件选项的触发条件不同，却经常产生相同的结果。[Effect](../core/effect/Effect.h) 将可复用的行为从触发来源中抽离，各类游戏对象通过组合效果表达自身能力。

例如，单体施毒和群体施毒共用[同一处理逻辑](../core/effect/EffectReg.cpp)，由战斗系统决定作用目标。已有行为可以通过配置重新组合，新增行为则集中扩展效果实现与注册表，无需在每种触发来源中分别实现。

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

    RD -->|getRooms| GC[GameContext]
    RD -->|Room Commands| RS[RemoteGameSession]
    GC -->|Owns| RS
    RS -->|Owns| RVM
    RS -->|Owns| N
    SR[SceneRouter] -->|update| GC
    RS -.->|notifyChange| SR
    SR -->|refresh| BS

    RS -.->|Inherits| OVM[ObservableObject]
    BVM -.->|Inherits| OVM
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
        RS
        GC[GameContext]
        SR[SceneRouter]
    end
```

客户端将界面交互与游戏状态分离。[场景](../client/gui/scene/BaseScene.h)负责输入与绘制，ViewModel 将核心对象或远端消息转换为[界面状态](../client/viewmodel/state/)。地图、事件和奖励共享冒险视图模型，[战斗场景](../client/gui/scene/BattleScene.cpp)则依赖统一的战斗接口。界面布局的调整不影响战斗规则，网络消息格式也由界面之外的模块处理。

[联机大厅](../client/gui/scene/RoomDiscoveryScene.cpp)保存搜索词、房间列表及当前选中的房间和角色，负责展示进度、错误与重连提示。它通过 [GameContext](../client/viewmodel/GameContext.h) 获取公开房间列表，将提交时选中的角色和房间号交给 [RemoteGameSession](../client/viewmodel/RemoteGameSession.h)。会话独立维护连接阶段、服务端房间状态和当前操作，切换到战斗或结算场景后仍能处理退房和断线。

### 5.5 GameSession 会话抽象

```mermaid
flowchart TD
    GC[GameContext] -->|Owns · unique_ptr| GS[GameSession]
    GC -->|Composition| DB[GameDatabase]
    GC -->|Composition| NC1["NetworkClient · HTTP"]

    LGS[LocalGameSession] -.->|Inherits| GS
    RGS[RemoteGameSession] -.->|Inherits| GS
    RGS -.->|Inherits| OO[ObservableObject]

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

[GameSession](../client/viewmodel/GameSession.h) 将两种模式的公共能力限定为提供战斗视图模型。[单机会话](../client/viewmodel/LocalGameSession.h)围绕同一局冒险组织地图与战斗，[联机会话](../client/viewmodel/RemoteGameSession.h)负责房间连接与远端战斗。地图探索和房间管理各自保留在对应模式中。

[GameContext](../client/viewmodel/GameContext.h) 管理当前会话，战斗场景通过多态接口使用它。会话决定操作由本地执行还是交给服务端，场景由此复用手牌展示、目标选择和回合交互。

### 5.6 MVVM 状态更新机制（单机与联机）

[ObservableObject](../client/viewmodel/ObservableObject.h) 统一发送状态变化通知，[SceneRouter](../client/gui/SceneRouter.cpp) 决定刷新当前场景还是切换场景。ViewModel 无需持有具体界面对象，两种模式也能共用这套通知机制。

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

[单机战斗视图模型](../client/viewmodel/LocalBattleViewModel.cpp)与冒险视图模型共享本地对局。一次出牌既可能改变手牌，也可能结束战斗。以结算后的冒险状态决定显示内容，可以避免战斗界面自行判断何时进入奖励或结算场景。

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

    Note over SR,RS: Main thread, every 0.05 s
    SR->>GC: update(dt)
    GC->>RS: update(dt)
    RS->>NC: getMessage()
    NC-->>RS: Messages
    loop Each message in this batch
        RS->>RS: Check revision and apply message
        RS->>VM: updateState() or clearPending()
    end
    RS->>RS: Advance room operation and timers
    opt State changed
        RS-->>SR: notifyChange() marks refresh pending
    end
    RS-->>GC: Return
    GC-->>SR: Return
    opt Refresh pending
        SR->>SR: run()
        SR->>GUI: refresh() or switch scene
        GUI->>VM: getBattleState()
        VM-->>GUI: BattleState
    end
```

[NetworkClient](../client/network/NetworkClient.cpp) 在互斥锁保护下收发排队消息。网络线程负责 WebSocket 读写，不访问界面。主线程上的 [SceneRouter](../client/gui/SceneRouter.cpp) 每 0.05 秒调用一次 `GameContext::update(dt)`，由 [RemoteGameSession](../client/viewmodel/RemoteGameSession.cpp) 调用 `getMessage()` 取出一批消息，检查版本、更新战斗与房间状态，再推进操作计时。

[RemoteBattleViewModel](../client/viewmodel/RemoteBattleViewModel.cpp) 将战斗指令入队后锁定重复输入，收到 `battle_ack` 后解除等待。联机时路由器只订阅会话。会话在批末至多调用一次 `notifyChange()`，空轮询、过期版本和重复确认不会触发刷新。即使服务端递增了版本号，只要房间和战斗内容相同，也会跳过刷新。回调只标记待刷新，路由器等 `update` 返回后再执行 `run()`，此时可以安全地销毁已退出的会话。

**房间操作与重连**

- 认证最多等待 4 秒。服务端先发送认证结果，有旧房间时再广播 `state`。客户端从认证成功起等待 1 秒，期间暂存建房或入房请求。收到恢复状态时先让用户选择，未发出的请求取消。窗口结束后，没有对应入房请求的首次房间广播仍会触发重连提示。
- 建房成功以返回的 `room_id` 为准，入房成功以目标房间的 `state` 为准。通用拒绝 `status = 0` 不含命令标识，无法单独确认退房结果或解除战斗等待。
- 普通退房和拒绝重连都发送 `leave_room`，收到本房间的有效 `room_closed` 后留在大厅。退出联机会话还会销毁会话并返回主菜单。被动关闭会在大厅提示用户并刷新列表。
- 已发送的房间请求等待 5 秒。超时只提示结果未确认，拒绝重连超时会重新显示选择框。断线时清理本地会话状态，再次连接后由服务端决定能否恢复。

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

客户端通过 HTTPS 处理账号请求和房间列表查询，通过 WSS 发送房间与战斗指令、接收服务端广播。服务端将账号、连接和房间分开管理。[用户仓库](../server/database/UserRepository.cpp)持久化账号与令牌，[通信层](../server/http/HttpServer.cpp)负责认证和消息分发，[房间管理器](../server/room/RoomManager.cpp)维护玩家归属及在线状态。[房间](../server/room/Room.cpp)持有参战角色和战斗对象，复用核心层规则。

由于房间按用户身份关联玩家，网络连接中断后仍可通过原账号返回保留的战局。房间状态只保存在进程内存中，因此重连能力不涵盖服务重启后的恢复。

### 5.8 数据驱动设计

```mermaid
flowchart LR
    JSON["JSON Files"] -->|Deserialize| LOAD["loadData<DefinitionType>()"]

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

[GameDatabase](../core/data/GameDatabase.cpp) 将[七类 JSON 配置](../assets/data/)组织为按 ID 查询的静态定义（Definition）。运行时对象依据定义创建，独立保存对局中的变化。例如，两张来自同一 `CardDefinition` 的[卡牌实例](../core/card/Card.cpp)可以分别处于已升级和未升级状态。

静态定义与运行时实例分离后，调整卡牌数值、遭遇组合或地图模板只需修改相应配置。配置能表达的行为范围由核心层提供，新的效果语义仍需扩展第 5.3 节的行为抽象。

## 6. 程序设计范式与 C++ 语言特性

项目以面向对象的方式组织游戏实体，在[战斗结算](../core/battle/Battle.cpp)中采用过程式编程，按回合阶段组织操作并在胜负确定时提前结束。跨类型的共用流程和界面数据转换则分别采用泛型编程与部分函数式编程思想。

### 6.1 STL 容器与常用标准库类型

| 应用场景           | 类型与设计考虑                                                                                                                                                                                             |
| :----------------- | :--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| 牌堆与印记         | [玩家牌堆](../core/entity/Player.h)使用 `std::vector`，便于按位置选择手牌和洗牌。[魔法师印记](../core/player/Mage.cpp)使用 `std::deque`，便于依次加入新印记和移除最早的印记。                            |
| 数据索引与房间管理 | [游戏数据库](../core/data/GameDatabase.h)和[房间管理器](../server/room/RoomManager.h)使用 `std::unordered_map` 按标识符查询。在线用户用 `std::unordered_set` 去重，房间号用 `std::string` 保留前导零。 |
| 选择结果与角色状态 | `std::pair` 将筛选后的可升级卡牌与原牌组位置关联。`std::optional` 表示是否有溢出的印记，`std::variant` 让[玩家界面状态](../client/viewmodel/state/PlayerState.h)只包含当前职业对应的专属数据。        |

### 6.2 函数模板与泛型 Lambda

[数据加载](../core/data/GameDatabase.cpp)和[场景切换](../client/gui/SceneRouter.cpp)都具有固定流程，差异集中在处理的类型上。函数模板 `loadData<DefinitionType>()` 让七类配置共用读取与索引逻辑，成员函数模板 `showScene<T>()` 则统一场景的创建、绑定和复用。新增类型时可以沿用已有流程。

局部的数据转换使用泛型 Lambda。例如，[联机房间](../server/room/Room.cpp)从玩家记录中提取参战对象时，以 `const auto&` 接收元素，既保留只读语义，又避免复制含有独占指针的记录。

### 6.3 组合、继承与运行时多态

**组合与封装。** [Player](../core/entity/Player.cpp) 组合牌组和遗物，通过常成员函数和常量引用向界面提供只读访问。牌堆转移规则集中在玩家对象内部，界面可以查看牌组，无需复制或直接修改它。

**继承与多态。** 职业类通过 `override` 定制角色虚函数，[BaseScene](../client/gui/scene/BaseScene.h)、[GameSession](../client/viewmodel/GameSession.h) 和 [BattleViewModel](../client/viewmodel/BattleViewModel.h) 则通过纯虚函数约定派生类必须提供的能力。场景刷新和战斗操作可经基类接口动态分派。在远端轮询等模式专属场景中，[GameContext](../client/viewmodel/GameContext.h) 才借助 RTTI 与 `dynamic_cast` 识别具体会话，使单机会话无需提供网络接口。

### 6.4 函数式编程思想与数据转换

[AdventureViewModel](../client/viewmodel/AdventureViewModel.h) 将对象到界面状态的映射交给 Lambda，使用 `std::transform`、迭代器和 `std::back_inserter` 生成独立的展示序列，保留原牌组的内容与顺序。转换遗物无需捕获外部数据，地图转换按值捕获当前节点、按引用读取可达集合并用 `std::find` 判断可达性，奖励转换则捕获 `this` 以查询卡牌定义。

函数对象也用于延后执行行为。[效果映射表](../core/effect/EffectReg.cpp)和[状态通知机制](../client/viewmodel/ObservableObject.h)通过 `std::function` 保存处理函数与回调，使效果的触发时机与具体行为、状态变化与界面响应相互独立。

### 6.5 智能指针与对象所有权

[Adventure](../core/adventure/Adventure.cpp) 和 [Room](../server/room/Room.h) 通过 `std::make_unique` 与 `std::unique_ptr` 管理各自的玩家对象，战斗仅借用玩家指针。所有权与对局生命周期一致，单场战斗结束不会销毁仍须保留的角色。

[GameContext](../client/viewmodel/GameContext.h) 独占当前会话，借助 RAII 和基类虚析构函数统一释放不同会话的资源。它与 [LocalGameSession](../client/viewmodel/LocalGameSession.h) 通过 `= delete` 禁止拷贝构造和赋值，避免复制资源管理对象或让副本继续引用原会话中的冒险。

### 6.6 移动语义

[GameContext](../client/viewmodel/GameContext.h) 在连接建立且令牌发送成功后，才通过 `std::move` 接管新会话。失败时临时会话自动释放，成功时无需复制连接或线程。[抽牌](../core/entity/Player.cpp)和[远端战斗状态更新](../client/viewmodel/RemoteBattleViewModel.cpp)同样利用移动语义转移已有数据，减少对卡牌内容和状态容器的重复复制。

### 6.7 JSON 解析与异常处理

客户端根据错误对后续操作的影响选择处理方式。[HTTP 请求](../client/network/NetworkClient.cpp)失败或响应解析异常时返回空的 `std::optional`。[房间查询](../client/viewmodel/GameContext.h)还会捕获字段缺失或类型不符引发的 `nlohmann::json::exception`，通过错误提示区分查询失败与暂无房间。

[联机会话](../client/viewmodel/RemoteGameSession.cpp)依赖连续、可解释的状态消息。遇到 JSON 异常或未知房间状态引发的 `std::invalid_argument` 时，会中止本批消息处理并断开连接，避免依据无效状态继续对局。

### 6.8 多线程编程与线程锁

**客户端。** [NetworkClient](../client/network/NetworkClient.cpp) 用 `std::thread` 接收 WebSocket 消息，主线程负责解析和界面更新。两者通过 `std::mutex` 保护连接标记与消息缓冲区，收取消息时用 `std::lock_guard` 按 RAII 管理锁。网络读取和 JSON 解析均在锁外进行，使接收线程能在主线程处理上一批消息时继续接收。会话退出时在锁外通过 `join()` 等待接收线程结束，再释放连接资源。

**服务端。** [RoomManager](../server/room/RoomManager.cpp) 将准入检查、玩家加入和归属更新放在同一临界区，避免并发请求争用最后一个位置。各房间共用管理器的互斥锁，跨房间操作也可能相互等待。[SessionManager](../server/http/SessionManager.cpp) 单独保护连接映射，发送期间持锁以防连接条目被移除，代价是慢速发送可能延迟其他连接操作。

## 7. 跨平台构建与软件交付

### 7.1 源码构建与依赖初始化

[顶层配置](../CMakeLists.txt)通过 `BUILD_CLIENT`、`BUILD_SERVER`、`BUILD_CLI`、`BUILD_TESTS` 分别控制四类目标。Core 不依赖图形引擎，Linux 服务端和 Apple Silicon 原生开发环境可以关闭客户端，只初始化 vcpkg。客户端命令见[构建与运行](../README.md#构建与运行)，Linux 服务端构建步骤见 [CI 配置](../.github/workflows/ci.yml)。

图形客户端的 [Windows 脚本](../scripts/download-dependencies.ps1)和 [Apple 平台脚本](../scripts/download-dependencies.sh)初始化子模块、引导 vcpkg，并调用 [Python 3 下载脚本](../scripts/download-deps-py3.py)获取引擎预编译库。补丁直接应用于 Cocos2d-x 子模块，首次准备后应保留这些改动。[引擎集成配置](../third_party/CMakeLists.txt)关闭内置 OpenSSL，改用 vcpkg 提供的库。

| 平台         | 约束与适配                                                                                                                                               |
| :----------- | :------------------------------------------------------------------------------------------------------------------------------------------------------- |
| Windows      | 预编译库要求 x86，顶层配置会拒绝 64 位客户端。[MSVC 补丁](../patches/cocos2d-x/windows-msvc-compat.patch)停用旧的预编译头设置，并修正 OpenAL 错误码类型。 |
| macOS 与 iOS | [Apple 工具链补丁](../patches/cocos2d-x/apple-toolchain-compat.patch)处理 `iconv_t` 类型转换和音频模块缺失的头文件。                                    |
| iOS          | [SDK 补丁](../patches/cocos2d-x/ios-sdk-compat.patch)按库名链接 zlib 和 iconv，避免依赖宿主机的绝对路径。                                                 |

### 7.2 客户端资源与软件分发

[客户端构建配置](../client/CMakeLists.txt)按平台安排资源。[游戏数据库](../core/data/GameDatabase.cpp)按相对路径加载配置，[网络客户端](../client/network/NetworkClient.cpp)为 HTTPS 和 WSS 设置仓库已跟踪的 [CA 证书包](../assets/certs/cacert.pem)。因此分发时要保留完整的 `assets/` 目录结构。macOS [启动入口](../client/gui/main.cpp)会切换到应用包的资源目录，iOS 则在生成 Xcode 工程时将资源纳入应用包。

- **Windows** 的 [Release 脚本](../scripts/package-windows.ps1)构建并启动客户端。分发时还需整理可执行文件、运行库和资源，压缩为 ZIP。
- **macOS** 的 [DMG 脚本](../scripts/package-macos.sh)通过 `copy_game_assets` 生成含资源的应用包，再制作磁盘映像。[签名脚本](../scripts/package-macos-sign.sh)支持 Developer ID 签名和可选的公证流程。
- **iOS** 的 [工程脚本](../scripts/package-ios.sh)生成并打开 Xcode 工程。[签名脚本](../scripts/package-ios-sign.sh)支持真机调试和 Release 归档。TestFlight 分发还需上传至 App Store Connect 并开放测试。

本地生成安装介质或归档后，团队仍须核验对应版本，再上传桌面附件或提供测试邀请。实际入口见[快速体验](../README.md#快速体验)。

### 7.3 服务端交付与部署

[GitHub Actions](../.github/workflows/ci.yml) 在推送至 `main` 或手动触发时于 Ubuntu 24.04 构建并上传 `game-server-linux-x64.tar.gz` 作为工作流产物。该流程仅打包服务端可执行文件，未运行测试、部署服务或创建 GitHub Release。

原部署环境为 Linux x86_64 云主机（2 vCPU、2 GB），复用团队成员的已备案域名。Nginx 将[客户端配置](../client/viewmodel/GameContext.h)中的 `https://game.shicirecite.cn` 和 `wss://game.shicirecite.cn/game/ws` 转发至[服务端](../server/main.cpp)监听的 `127.0.0.1:8080`。部署时还需提供 `assets/data/` 及数据库 `test.db` 和日志的写入权限。当前公网可用性需在发布前验证。

## 8. 软件测试与质量保障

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
    LOG -->|192 AI Games| GTEST

    GTEST -->|Replay and Assert| CORE

    subgraph Environment[Reproduction Environment]
        MSVC[Windows / MSVC]
    end

    MSVC -.->|Consistent Random Sequence| GTEST
```

| 测试方式                       | 规模与结果                                                                                                                                                                       |
| :----------------------------- | :------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| CLI 人工测试                   | [game_cli](../cli/main.cpp) 记录种子、职业、路线、操作和预期值。[50 局人工日志](../test/replay/)的终局为 27 胜、23 负。                                                            |
| GoogleTest 回放                | [ReplayTest.cpp](../test/ReplayTest.cpp) 注册 `ManualReplay` 50 例和 `AIReplay` 192 例，共 242 例。由 [CTest](../test/CMakeLists.txt) 发现，实际通过数以 Windows MSVC 运行结果为准。            |
| DeepSeek-Flash-1017 探索性测试 | [独立归档](../test/replay/ai/README.md)收录 192 局，164 胜、28 负，另有 8 局未收录。人工复核修正 9 处预期值并保留[逐局索引](../test/replay/ai/index.csv)。|

表中胜负取自终局断言，不能据此推断回放是否通过。回放器在创建冒险前重设[随机数引擎](../core/utils/Random.h)，逐条校验节点可达性、操作返回值、生命值、能量、牌数和终局，使用 `SCOPED_TRACE` 定位失败指令。该机制供开发测试使用，GUI 未提供种子复盘入口。

固定种子可复现 `std::mt19937` 序列，但 `std::shuffle` 和 `std::uniform_int_distribution` 的实现可能随标准库而异。正式单人冒险默认生成随机地图。两组[回放测试](../test/ReplayTest.cpp)均显式调用 `Adventure(database, id, false)`，使用固定地图以匹配历史日志。复现需匹配录制时的 Windows/MSVC 标准库、地图模式、游戏规则及配置。初始化 vcpkg 后，可在 x86 MSVC 开发环境运行以下命令。

```powershell
cmake --preset windows -B build/windows-replay -DBUILD_CLIENT=OFF -DBUILD_SERVER=OFF -DBUILD_CLI=OFF -DBUILD_TESTS=ON
cmake --build build/windows-replay --target game_test
ctest --test-dir build/windows-replay -N -R "ManualReplay|AIReplay"
ctest --test-dir build/windows-replay -R "ManualReplay|AIReplay" --output-on-failure --no-tests=error
```

## 9. 团队协作与开发过程

三名成员按第 2 章分工，以[策划案](game-design.md)约定规则，以核心接口和界面状态结构衔接并行开发。团队按[协作规范](../CONTRIBUTING.md)使用 Git 分支和 GitHub 合并请求集成功能、修复与测试记录。

## 10. AI 辅助开发说明

[AI 使用记录](ai-records/)按开发阶段记录了生成内容与人工复核过程。早期记录中的依赖方案反映当时的设计，最终依赖见第 3 章。Kimi 辅助起草策划案和冒险地图，Gemini 协助[核查规则](ai-records/008-logic-audit-fixes.md)并通过[开发问答](ai-records/009-dev-chat-transcript.md)协助排查网络握手与断线问题。团队评审后确定五层冒险和双人首领战，并人工设计、核对本报告的架构图。

ChatGPT 辅助生成[构建配置](ai-records/001-cmake-vcpkg.md)、[依赖脚本](ai-records/002-python3-migration.md)、[卡面插图](<ai-records/004-card%20face-assets.md>)和[初版回放测试](../test/ReplayTest.cpp)。成员调整平台配置并验证 macOS 联合构建与依赖下载。[账号操作](../client/viewmodel/GameContext.h)及[远端消息处理](../client/viewmodel/RemoteGameSession.cpp)中的部分生成代码经人工核验后采用。DeepSeek 辅助第 8 章的探索性测试，成员复核预期值。Codex 辅助整理报告、精简文字并比对源码和日志。

开发者与 ChatGPT 讨论联机会话架构后，由 Codex 按确认的方案重构。ChatGPT 协助审查分支并分析 iPad 崩溃，开发者使用 LLDB 定位问题、修改场景生命周期管理并在真机验证。详见 [AI-010：联机会话重构与 iOS 闪退排查](ai-records/010-remote-session-refactoring.md)。

## 11. 项目总结与不足

单机冒险与联机首领战复用核心规则和战斗界面，会话接口隔离了本地结算与远端请求。当前重连依赖内存中的房间，跨版本回放受地图及随机实现影响。后续可保存战局快照，在日志中记录规则、地图与工具链版本，并补充各平台安装、跨端联机和内存检查记录。

## 12. 参考资料与资源声明

- 玩法与设计参考 [Slay the Spire](https://www.megacrit.com/) 和[项目策划案](game-design.md)。
- 技术资料包括 [Cocos2d-x](https://github.com/cocos2d/cocos2d-x)、[CMake Presets](https://cmake.org/cmake/help/latest/manual/cmake-presets.7.html)、[vcpkg](https://learn.microsoft.com/vcpkg/)、[nlohmann/json](https://json.nlohmann.me/)、[cpp-httplib](https://github.com/yhirose/cpp-httplib)、[SQLiteCpp](https://github.com/SRombauts/SQLiteCpp) 和 [GoogleTest 参数化测试](https://google.github.io/googletest/advanced.html#value-parameterized-tests)。

[角色与敌人](../assets/player_and_enemy/README.md)的[许可文件](../assets/player_and_enemy/LICENSE.txt)、[按钮](../assets/UI/button/License.txt)、[像素背景](../assets/background/1-pixel-parallax-world-v1.0/LICENSE.txt)及[奇幻背景](../assets/background/Fantasy_VN_Backgrounds_PNG_v1.0/Fantasy_VN_Backgrounds_PNG/LICENSE.txt)附有 CC0 说明，适用范围限于相应素材包。[卡面插图](../assets/card_face/)的生成方式见第 10 章。音乐、音效及其他未匹配许可文件的素材仍需逐项确认来源、署名和再分发条件。第三方库及引擎代码遵循各自许可。
