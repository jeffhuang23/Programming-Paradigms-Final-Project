// Silent.cpp

#include "player/Silent.h"

namespace game::core {
// REVIEW: 重写中毒加成查询函数，恒定返回1。
int Silent::getPoisonBonus() const {
    return 1;
}

// REVIEW: 将 value 累加至 infiniteBlade，
// 表示每回合开始时生成的小刀数量。
void Silent::applyInfiniteBlade(int value) {
    infiniteBlade += value;
}
} // namespace game::core