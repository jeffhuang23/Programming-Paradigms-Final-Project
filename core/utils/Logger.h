#ifndef GAME_CORE_LOGGER_H
#define GAME_CORE_LOGGER_H

#include <spdlog/spdlog.h>

namespace game::core::logger {
// 由客户端、服务端或测试程序入口调用一次。
inline void init(){
    spdlog::set_level(spdlog::level::debug);
    spdlog::set_pattern("[%H:%M:%S] [%^%l%$] %v");
}
}

#endif
