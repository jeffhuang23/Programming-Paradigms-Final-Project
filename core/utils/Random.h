// Random.h

// https://chatgpt.com/s/t_6b16944fc2e88191817ce94aeb6107e4
// 除了 Adventure.cpp 外所有 log 均由 Chatgpt 生成，由人工进行核验

#ifndef RANDOM_H
#define RANDOM_H

#include <random>

#include "utils/Logger.h"

namespace game::core::random {
inline std::mt19937 engine = [] {
    const auto seed = std::random_device{}();
    logger::log->info("[Random] Initial seed: {}", seed);
    return std::mt19937(seed);
}();
}

#endif // RANDOM_H
