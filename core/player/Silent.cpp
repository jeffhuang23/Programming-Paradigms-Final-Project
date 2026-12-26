// Silent.cpp

#include "player/Silent.h"
#include "utils/Logger.h"

namespace game::core {
// 重写中毒加成查询函数，恒定返回1。
int Silent::getPoisonBonus() const {
    return 1;
}

// 将 value 累加至 infiniteBlade，
// 表示每回合开始时生成的小刀数量。
void Silent::applyInfiniteBlade(int value) {
    infiniteBlade += value;
    logger::log->debug("[Silent] Infinite blade: delta={}, current={}", value, infiniteBlade);
}

void Silent::roundBegin() {
    Player::roundBegin();
    for (int i = 0; i < infiniteBlade; i++) {
        getCard(30);
    }
}

// 调用 Player::initialBattle()，
// 清零无限刀刃的层数。
void Silent::initialBattle() {
    Player::initialBattle();
    infiniteBlade = 0;
}

int Silent::getInfiniteBlade() const {
    return infiniteBlade;
}

} // namespace game::core
