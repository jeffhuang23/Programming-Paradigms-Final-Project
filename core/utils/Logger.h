#ifndef LOGGER_H
#define LOGGER_H

#include <spdlog/spdlog.h>
#include <spdlog/sinks/basic_file_sink.h>

namespace game::core::logger {

inline auto log = spdlog::basic_logger_mt("core", "logs/core.log");

}

#endif
