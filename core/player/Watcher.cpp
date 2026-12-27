// Watcher.cpp

#include "player/Watcher.h"
#include "utils/Logger.h"

namespace game::core {
// 获取观者当前状态
WatcherStatus Watcher::getStatus() const {
    return currentStatus;
}

// 重写观者的攻击伤害结算函数。
// 若当前处于愤怒姿态，则 value 乘以2。
// 调用 Character::applyDamage(value) 完成伤害结算。
void Watcher::applyDamage(double value) {
    if (currentStatus == WatcherStatus::ANGRY) {
        value *= 2;
    }
    Character::applyDamage(value);
}

// 将观者的当前姿态切换为 status。
// 1. 若目标姿态与当前姿态相同，则直接返回。
// 2. 若切换前处于平静姿态，则调用 applyEnergy(2)。
// 3. 将 currentStatus 修改为 status。
// 4. 将 statusChangeTime 加1。
void Watcher::changeStatus(WatcherStatus status) {
    if (currentStatus == status) {
        return;
    }
    if (currentStatus == WatcherStatus::CALM) {
        applyEnergy(2);
    }
    logger::log->debug("[Watcher] Stance: {} -> {}", static_cast<int>(currentStatus), static_cast<int>(status));
    currentStatus = status;
    statusChangeTime += 1;
}

// 获取观者切换次数
int Watcher::getStatusChangeTime() const {
    return statusChangeTime;
}

// 调用 Player::initialBattle()，
// 将姿态直接重置为 NEUTRAL，清零姿态切换次数。
void Watcher::initialBattle() {
    Player::initialBattle();
    currentStatus = WatcherStatus::NEUTRAL;
    statusChangeTime = 0;
}
} // namespace game::core
