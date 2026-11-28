# AI-002：Cocos2d-x 依赖下载脚本移植

- 日期：2026-11-28
- AI 工具：ChatGPT

## 遇到的问题

Cocos2d-x 4.0 原版 `download-deps.py` 使用 Python 2.7，不能直接在当前 Python 3 环境下运行。

## AI 生成及辅助修改内容

ChatGPT 根据原版脚本生成 Python 3 兼容版本，调整网络请求、用户输入、响应头读取、文件操作及字符串与字节类型等接口，保留依赖下载、解压和安装功能。

涉及文件：`scripts/download-deps-py3.py`（原始来源为 Cocos2d-x 4.0 的 `download-deps.py`，MIT 许可证）。

## 验证情况

已在 macOS 上实际运行修改后的脚本，成功完成 `metal-support-22` 依赖包下载、解压及安装。