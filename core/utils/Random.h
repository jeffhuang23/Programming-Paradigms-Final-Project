#ifndef RANDOM
#define RANDOM

#include <random>

namespace game::core::random {
    inline std::mt19937 engine(std::random_device{}());
}

#endif