// SceneFont.h

// 以下字体适配代码由ChatGPT生成，经人工审核无误后使用。
// 链接：https://chatgpt.com/s/t_6b278a52e4e88191aa89536148227af8
#ifndef SCENE_FONT_H
#define SCENE_FONT_H

namespace game::client {

#if defined(_WIN32) || defined(__WIN32)

inline constexpr const char* GUI_FONT = "Microsoft YaHei";

#elif defined(__APPLE__)

inline constexpr const char* GUI_FONT = "PingFang SC";

#else

inline constexpr const char* GUI_FONT = "Arial";

#endif

} // namespace game::client

#endif // SCENE_FONT_H
