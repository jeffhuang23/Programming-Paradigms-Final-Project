#ifndef RANDOM
#define RANDOM

#include <random>
#include "utils/Logger.h"

namespace game::core::random {
inline std::mt19937 engine = [] {
    const auto seed = std::random_device{}();
    logger::log->info("[Random] Initial seed: {}", seed);
    return std::mt19937(seed);
}();
}

#endif