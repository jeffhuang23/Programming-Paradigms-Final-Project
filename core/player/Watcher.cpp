// Watcher.cpp

#include "player/Watcher.h"

namespace game::core {
// REVIEW: 获取观者当前状态
WatcherStatus Watcher::getStatus() const{
    return currentStatus;
} 

// REVIEW: 重写观者的攻击伤害结算函数。
// 若当前处于愤怒姿态，则 value 乘以2。
// 调用 Character::applyDamage(value)，并返回其结果。
int Watcher::applyDamage(double value){
    if(currentStatus == WatcherStatus::ANGRY)
    {
        value *= 2;
    }
    return Character::applyDamage(value);
} 

// REVIEW: 将观者的当前姿态切换为 status。
// 1. 若目标姿态与当前姿态相同，则直接返回。
// 2. 若切换前处于平静姿态，则调用 applyEnergy(2)。
// 3. 将 currentStatus 修改为 status。
// 4. 将 statusChangeTime 加1。
void Watcher::changeStatus(WatcherStatus status){
    if(currentStatus == status)
    {
        return;
    }
    if(currentStatus == WatcherStatus::CALM)
    {
        applyEnergy(2);
    }
    currentStatus = status;
    statusChangeTime += 1;
} 

// REVIEW: 获取观者切换次数
int Watcher::getStatusChangeTime() const{
    return statusChangeTime;
}
}