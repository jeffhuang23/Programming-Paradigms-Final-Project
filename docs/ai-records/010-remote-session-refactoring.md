# AI-010：联机会话重构与 iOS 闪退排查

- 重构日期：2026-12-24（提交 `8a19b08`，分支 `refactor/room-discovery`）
- AI 工具：ChatGPT、Codex
- 历史记录：[AI-009 开发问答](009-dev-chat-transcript.md)（2026-12-12 至 12-13 联机部分）

## 任务背景与架构设计

项目负责人在架构审查中发现，`RoomDiscoveryViewModel` 既管理大厅筛选和选择，又保存待发送请求、重连标记和远端状态快照。`SceneRouter` 还单独跟踪退房结果，造成状态冗余，房间操作的职责边界也不清晰。大厅依据 `pollRemote()` 的布尔返回值决定是否刷新，与项目其他模块使用的观察者通知机制不统一。

项目负责人结合现有 MVVM 架构，与 ChatGPT 讨论职责划分、接口迁移、观察者通知和网络消息调度，最终确定删除 `RoomDiscoveryViewModel`，将 `ObservableViewModel` 泛化为 `ObservableObject`，并保留主线程网络轮询。具体分工如下。

- `RoomDiscoveryScene` 管理搜索、筛选、房间列表、房间及角色选择，显示操作结果和重连提示。
- `GameContext` 管理公共 HTTP 接口、资源及会话的创建与销毁。
- `RemoteGameSession` 继承 `ObservableObject`，管理连接、房间状态、异步操作和断线重连。
- `SceneRouter` 保留每 0.05 秒一次的主线程调度。会话处理整批消息后按需通知，路由器等 `update()` 返回后再刷新或切换场景，避免在回调中销毁正在更新的会话。

## 代码实现与审查

[初版消息处理](https://chatgpt.com/s/t_6b1a731469fc819193e05434b9a93020)由 ChatGPT 生成，经人工核验后采用。Antigravity (Gemini) 曾协助实现 `pollRemote()`、重连提示、拒绝计数、房间列表静默刷新和退房等待。开发者根据联机实测修正了退房后列表残留、服务器拒绝无提示等问题。旧实现见重构前的 `34c7b61` 和 AI-009。

项目负责人明确架构方案和重构要求后，使用 Codex 实施代码重构并更新相关文档。开发者已完成基类改名和继承关系调整，Codex 在此基础上完成以下工作。

- 同步 `ObservableObject` 的文件名、头文件保护宏和引用，更新 CMake 源文件清单、README 及 Mermaid 架构图。
- 将大厅界面状态迁入 `RoomDiscoveryScene`，调整 `GameContext` 的会话创建、复用和更新入口。将建房、入房、退房、重连和超时处理迁入 `RemoteGameSession`，用 `RoomNotice` 传递操作反馈，移除拒绝计数。
- 调整 `RemoteBattleViewModel` 的状态比较和确认处理，由会话按批次通知变化。精简路由接口，移除对轮询返回值的依赖。调整战斗和结算界面的退出提示、战斗操作限制，并补齐原有退出弹窗的声明。

重构保留了服务端协议及 `NetworkClient` 的收发和线程同步机制。项目负责人在 ChatGPT 协助下审查重构后的 GitHub 分支，重点检查请求超时后的迟到响应、认证和恢复消息分批到达、通用拒绝消息的归属，以及通知回调和场景切换期间的对象生命周期。拒绝重连后仍需等待 `room_closed`，超时不能作为退房成功的依据。

## iOS 闪退调试

项目负责人在 Mac 和 iPad 上进行联机测试时，发现 macOS 客户端运行正常，但 iPad 进入联机大厅时偶发 `EXC_BAD_ACCESS`。项目负责人通过命令行 LLDB 连接 iPad 真机，在 ChatGPT 协助下依次查看崩溃调用栈、检查 `GameContext` 指针、设置硬件内存监视点，再对 `RoomDiscoveryScene` 析构函数设置断点。析构时的调用栈揭示了场景被提前释放的路径。

1. [SceneRouter::showScene()](../../client/gui/SceneRouter.cpp) 创建并绑定新场景，在交给 `Director` 之前调用 `refresh()`。
2. [RoomDiscoveryScene](../../client/gui/scene/RoomDiscoveryScene.cpp) 首次刷新时通过 `refreshRooms()`、`GameContext::getRooms()` 和 `NetworkClient::post()` 请求房间列表。
3. httplib 在 DNS 解析期间进入嵌套的 `CFRunLoop`，Cocos2d-x 主循环重入并清理 `AutoreleasePool`。此时 `Director` 尚未持有新场景，场景随之析构。
4. 网络请求返回后，尚未结束的 `refresh()` 继续访问已释放的场景，发生释放后使用（Use-After-Free）。

根据 ChatGPT 的建议，项目负责人在新场景创建后调用 `retain()`，待 `replaceScene()` 或 `runWithScene()` 将场景交给 `Director` 后再调用 `release()`。这项真机调试后的修复独立于重构提交 `8a19b08`。

## 验证情况

- **构建与本地检查**：Codex 完成 macOS x86_64 客户端编译和链接，并用独立 C++ 程序模拟网络收发，结合项目的 `RoomManager` 检查双人入房、暂停与恢复、退房、超时及批量通知。该检查未经过真实 WebSocket 链路。
- **人工验证**：项目负责人完成 Mac 与 iPad 联机测试，并在修复后使用 iPad 真机复测进入大厅的流程。分支审查和真机复测未覆盖所有弱网、迟到响应及反复断线重连的时序。

## 对话链接

- ChatGPT 架构讨论：TODO
- Codex 重构提示词与实施记录：TODO
- ChatGPT GitHub 分支审查：TODO
- ChatGPT iPad 真机 LLDB 调试：TODO
