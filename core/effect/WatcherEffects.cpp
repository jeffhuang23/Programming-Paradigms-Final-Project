// WatcherEffects.cpp

#include <vector>

#include "effect/EffectFunctions.h"
#include "entity/Character.h"
#include "entity/Player.h"
#include "player/Watcher.h"

namespace game::core::effect {
// REVIEW: 根据 source 本回合已使用的攻击牌数量计算伤害。
// 1. 使用 dynamic_cast<Player*>(&source) 获取玩家对象。
// 2. 基础伤害为 value + 3 * getAttackTimes()。
// 3. 复用 damage() 对 target 造成攻击伤害。
void rotate_damage(Character& source, const std::vector<Character*>& target, int value){
    Player* player = dynamic_cast<Player*>(&source);
    if(player != nullptr)
    {
        damage(source, target, value + 3 * player->getAttackTimes());
    }
}

// REVIEW: 控制 target 中观者的愤怒姿态。
// 使用 dynamic_cast<Watcher*>() 获取存活的观者对象。
// value 为1时调用 changeStatus(WatcherStatus::ANGRY)。
// value 为0且当前处于愤怒姿态时，切换至中立姿态。
void angry_mood(Character&, const std::vector<Character*>& target, int value){
    for(Character* character : target)
    {
        Watcher* watcher = dynamic_cast<Watcher*>(character);
        if(watcher != nullptr && watcher->isAlive())
        {
            if(value == 1)
            {
                watcher->changeStatus(WatcherStatus::ANGRY);
            }
            else if(value == 0 && watcher->getStatus() == WatcherStatus::ANGRY)
            {
                watcher->changeStatus(WatcherStatus::NEUTRAL);
            }
        }
    }
}

// REVIEW: 控制 target 中观者的平静姿态。
// 使用 dynamic_cast<Watcher*>() 获取存活的观者对象。
// value 为1时调用 changeStatus(WatcherStatus::CALM)。
// value 为0且当前处于平静姿态时，切换至中立姿态。
void calm_mood(Character&, const std::vector<Character*>& target, int value){
    for(Character* character : target)
    {
        Watcher* watcher = dynamic_cast<Watcher*>(character);
        if(watcher != nullptr && watcher->isAlive())
        {
            if(value == 1)
            {
                watcher->changeStatus(WatcherStatus::CALM);
            }
            else if(value == 0 && watcher->getStatus() == WatcherStatus::CALM)
            {
                watcher->changeStatus(WatcherStatus::NEUTRAL);
            }
        }
    }
}

// REVIEW: 根据观者本场战斗的姿态切换次数增加护盾。
// 1. 使用 dynamic_cast<Watcher*>() 获取存活的观者对象。
// 2. 护盾值为 value + 3 * getStatusChangeTime()。
// 3. 调用观者对象的 applyBlock()。
void mind_castle(Character&, const std::vector<Character*>& target, int value){
    for(Character* character : target)
    {
        Watcher* watcher = dynamic_cast<Watcher*>(character);
        if(watcher != nullptr && watcher->isAlive())
        {
            watcher->applyBlock(value + 3 * watcher->getStatusChangeTime());
        }
    }
}

// REVIEW: 若 source 为处于愤怒姿态的观者，则造成 value 点基础攻击伤害。
// 使用 dynamic_cast<Watcher*>(&source) 判断职业，
// 满足姿态条件时直接复用 damage(source, target, value)。
void if_angry_mood_damage(Character& source, const std::vector<Character*>& target, int value){
    Watcher* watcher = dynamic_cast<Watcher*>(&source);
    if(watcher != nullptr && watcher->getStatus() == WatcherStatus::ANGRY)
    {
        damage(source, target, value);
    }
}

// REVIEW: 若 source 为未处于愤怒姿态的观者，则造成 value 点基础攻击伤害。
// 使用 dynamic_cast<Watcher*>(&source) 判断职业，
// 满足姿态条件时直接复用 damage(source, target, value)。
void other_mood_damage(Character& source, const std::vector<Character*>& target, int value){
    Watcher* watcher = dynamic_cast<Watcher*>(&source);
    if(watcher != nullptr && watcher->getStatus() != WatcherStatus::ANGRY)
    {
        damage(source, target, value);
    }
}

} // namespace game::core::effect