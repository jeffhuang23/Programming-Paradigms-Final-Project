#ifndef LOGGER_H
#define LOGGER_H

#include <cstdlib>
#include <string>

#ifdef __APPLE__
#include <filesystem>
#endif

#include <spdlog/spdlog.h>
#include <spdlog/sinks/basic_file_sink.h>

#ifdef __ANDROID__
#include <spdlog/sinks/null_sink.h>
#endif

namespace game::core::logger {

#if defined(__ANDROID__)

inline auto log = spdlog::null_logger_mt("core");

#elif defined(__APPLE__)

inline std::string getLogPath() {
    auto path = std::filesystem::path(std::getenv("HOME"))
        / "Library" / "Logs" / "Slay the Summit";

    std::filesystem::create_directories(path);

    return (path / "core.log").string();
}

inline auto log = spdlog::basic_logger_mt("core", getLogPath());

#else

inline auto log = spdlog::basic_logger_mt("core", "logs/core.log");

#endif

}

#endif