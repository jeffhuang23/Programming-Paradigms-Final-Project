// Logger.h

#ifndef LOGGER_H
#define LOGGER_H

#include <cstdlib>
#include <string>

#ifdef __APPLE__
#include <filesystem>
#endif

#include <spdlog/sinks/basic_file_sink.h>
#include <spdlog/spdlog.h>

namespace game::core::logger {

#ifdef __APPLE__

inline std::string getLogPath() {
    auto path = std::filesystem::path(std::getenv("HOME")) / "Library" / "Logs" / "Slay the Summit";

    std::filesystem::create_directories(path);

    return (path / "core.log").string();
}

inline auto log = spdlog::basic_logger_mt("core", getLogPath());

#else

inline auto log = spdlog::basic_logger_mt("core", "logs/core.log");

#endif

}

#endif // LOGGER_H
