// SceneFont.h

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

#endif