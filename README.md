# Slay the Summit（迷雾尖塔）

《程序设计范式》课程期末项目，一款支持 Windows、macOS 和 iOS 的卡组构筑冒险游戏。玩家可以从四种职业中选择角色，在随机地图上收集卡牌和遗物，也可以与另一名玩家组队挑战首领。

[快速体验](#快速体验) · [构建与运行](#构建与运行) · [打包与发布](#打包与发布) · [课程技术报告](docs/technical-report.md)

## 快速体验

课程提交包计划提供以下三种体验方式。

| 平台 | 获取与启动 |
| :-- | :-- |
| Windows（x86）| 取得 ZIP 后完整解压，双击快捷方式即可运行。|
| macOS 14.0 起（x86_64）| 打开 DMG，将 Slay the Summit 拖入“应用程序”。Apple Silicon 需要 Rosetta 2|
| iPhone / iPad（系统 17.0 起） | 使用 iPad/iPhone 下载 [Testflight](https://apps.apple.com/cn/app/testflight/id899247664) 后，打开[链接](https://testflight.apple.com/join/WujNXZr8) 进行测试。|

首次游玩可选“游客模式”进入“单人冒险”。双人联机需要两人分别登录，在大厅选择角色，由一人创建房间，另一人加入。联机依赖服务端在线。

## 技术栈

使用 C++17 编写共享规则与服务端，客户端采用 Cocos2d-x 4.0 和 MVVM。nlohmann/json 解析配置与消息，cpp-httplib 和 OpenSSL 负责 HTTPS 与 WSS，SQLiteCpp 持久化账号数据，spdlog 记录日志。项目使用 CMake、vcpkg 和 GoogleTest 构建与测试。

## 项目结构

```text
.
├── assets/       游戏配置、美术、音频与 CA 证书包
├── core/         冒险、战斗、角色与效果结算
├── client/       图形界面、视图模型、会话、网络与平台入口
├── server/       账号、连接与双人房间
├── cli/          命令行冒险与操作记录
├── test/         回放测试与对局日志
├── third_party/  Cocos2d-x 与 vcpkg 子模块
├── patches/      引擎兼容性补丁
├── scripts/      依赖初始化、构建与打包脚本
└── docs/         技术报告、策划案与 AI 使用记录
```

## 构建与运行

请用 Git 克隆仓库，在项目根目录运行以下命令。脚本会初始化子模块，GitHub 的源码 ZIP 不含 Git 元数据。请先安装 Git、CMake 3.21 或更高版本及 Python 3。Windows 和 macOS 桌面构建还需要 Ninja。

### Windows 客户端

安装 Visual Studio 或 Build Tools 的“使用 C++ 的桌面开发”工作负载、MSVC x86 工具和 Windows SDK。打开 **x86 Native Tools Command Prompt**，确认可以运行 `python`、`cmake` 和 `ninja`。

运行如下两个脚本：

```powershell
powershell -ExecutionPolicy Bypass -File .\scripts\download-dependencies.ps1
powershell -ExecutionPolicy Bypass -File .\scripts\package-windows.ps1
```

即可打开游戏。

此后可在项目根目录直接启动游戏。

```powershell
.\build\windows\client\game_client.exe
```

### macOS 客户端

以下 Apple 预设使用 Apple Silicon 主机。安装 Xcode 及命令行工具，确保 `python3` 与 `Rosetta 2` 转译工具可用。`scripts/download-dependencies.sh` 脚本仅需运行一次。

```bash
bash scripts/download-dependencies.sh
bash scripts/package-macos.sh
```

运行完成后会打开dmg磁盘镜像，将编译完成的游戏拖入Application文件夹后即可打开并运行游戏。

### iOS 客户端

如果`scripts/download-dependencies.sh`已运行，则可以跳过第一个脚本，直接运行第二个脚本。

```bash
bash scripts/download-dependencies.sh
bash scripts/package-ios.sh
```

脚本会生成并打开 Xcode 工程。当前预设面向 arm64 真机（`iphoneos`），请配置签名后选择设备编译运行。模拟器需要兼容的依赖和构建配置。

## 打包与发布

项目提供 Windows、macOS 和 iOS 三个平台的构建脚本。正式发布的客户端通过 ZIP、DMG 和 TestFlight 分发。

macOS 和 iOS 的签名发布脚本 `package-macos-sign.sh` 与 `package-ios-sign.sh` 依赖特定的 Apple Developer 账号及签名配置，其他开发者需根据自身环境调整后使用。

## 自动化测试

项目通过 GoogleTest 注册 242 条固定地图回放，包含 50 条人工对局和 192 条 AI 对局。

回放以录制日志时的 Windows x86 MSVC 环境为准。不同标准库的洗牌和随机分布实现可能导致回放结果不同。测试目标可以独立构建，无需先编译图形客户端。

测试数据和运行命令见[课程技术报告第 8 章](docs/technical-report.md#8-软件测试与质量保障)。

## 技术文档

- [课程技术报告](docs/technical-report.md)涵盖玩法、系统架构、程序设计范式、工程化与测试。
- [游戏策划案](docs/game-design.md)记录玩法设计，[AI 使用记录](docs/ai-records/)说明辅助开发与人工复核过程。

## 团队成员与贡献

| 团队成员     | 主要职责                                                                                      | 综合贡献比例 |
| :----------- | :-------------------------------------------------------------------------------------------- | :----------: |
| 黄晨轩       | 核心层架构与主要逻辑、ViewModel、GUI 基础框架、服务端开发与部署、三平台适配与构建、集成与测试 |     50%     |
| 别尔得·木赛 | 游戏策划与机制设计、部分核心逻辑、非战斗界面设计与实现                                        |     25%     |
| 金垚         | 美术与音乐资源选取、整理及配置、部分核心逻辑、战斗界面设计与实现                              |     25%     |

## License

Copyright © 2026 Slay the Summit Contributors.
All Rights Reserved.

本项目仅供课程评审、学习参考及项目展示。
未经授权，不得直接复用、修改或分发本项目的原创代码，
法律及平台条款另有规定的除外。

第三方库及素材遵循各自的许可协议与版权条款。

详见 [LICENSE](LICENSE)。
