// CharacterEffects.cpp

#include <vector>

#include "effect/EffectFunctions.h"
#include "entity/Character.h"
#include "player/Watcher.h"

namespace game::core::effect {

// REVIEW: 对 target 中的所有存活角色造成攻击伤害。
// 1. 基础伤害 value 加上 source 的力量值。
// 2. 若 source 处于虚弱状态，伤害乘以0.75。
// 3. 若 source 为观者且处于愤怒姿态，伤害乘以2。
//    使用 dynamic_cast<Watcher*>(&source) 判断职业。
// 4. 使用 double 保存伤害计算结果，不提前取整。
// 5. 遍历 target，跳过死亡角色，调用 applyDamage()。
// 静电释放由 Battle 在每次效果执行后统一结算。
// 受击方的伤害修正及实际伤害结算由 applyDamage() 负责。
void damage(Character& source, const std::vector<Character*>& target, int value) {
    double totalDamage = static_cast<double>(value) + source.getStrength();
    if(source.getWeak() > 0)
    {
        totalDamage *= 0.75;
    }
    Watcher* watcher = dynamic_cast<Watcher*>(&source);
    if(watcher != nullptr && (watcher->getStatus() == WatcherStatus::ANGRY))
    {
        totalDamage *= 2;
    }
    for(Character* character : target)
    {
        if(character == nullptr || !character->isAlive())
        {
            continue;
        }
        character->applyDamage(totalDamage);
    }
}
// 为 target 中的所有存活角色增加 value 点护盾。
// 遍历 target，跳过死亡角色，调用 applyBlock(value)。
void block(Character&, const std::vector<Character*>& target, int value) {
    for (Character* character : target) {
        if (!character->isAlive()) {
            continue;
        }
        character->applyBlock(value);
    }
}
// 为 target 中的所有存活角色恢复 value 点生命值。
// 遍历 target，跳过死亡角色，调用 applyHeal(value)。
void heal(Character&, const std::vector<Character*>& target, int value) {
    for (Character* character : target) {
        if (!character->isAlive()) {
            continue;
        }
        character->applyHeal(value);
    }
}
// 为 target 中的所有存活角色增加 value 点力量。
// 遍历 target，跳过死亡角色，调用 applyStrength(value)。
void strength(Character&, const std::vector<Character*>& target, int value) {
    for (Character* character : target) {
        if (!character->isAlive()) {
            continue;
        }
        character->applyStrength(value);
    }
}
// 为 target 中的所有存活角色施加中毒效果。
// 1. 调用 source.getPoisonBonus() 获取额外中毒层数。
// 2. 实际施加层数为 value + source.getPoisonBonus()。
// 3. 遍历 target，跳过死亡角色，调用 applyPoison()。
void poison(Character& source, const std::vector<Character*>& target, int value) {
    int totalPoison = value + source.getPoisonBonus();
    for (Character* character : target) {
        if (!character->isAlive()) {
            continue;
        }
        character->applyPoison(totalPoison);
    }
}
// 为 target 中的所有存活角色增加 value 层虚弱。
// 遍历 target，跳过死亡角色，调用 applyWeak(value)。
void weak(Character&, const std::vector<Character*>& target, int value) {
    for (Character* character : target) {
        if (!character->isAlive()) {
            continue;
        }
        character->applyWeak(value);
    }
}

// 为 target 中的所有存活角色增加 value 层易伤。
// 遍历 target，跳过死亡角色，调用 applyVulnerable(value)。
void vulnerable(Character&, const std::vector<Character*>& target, int value) {
    for (Character* character : target) {
        if (!character->isAlive()) {
            continue;
        }
        character->applyVulnerable(value);
    }
}

// 将 target 中所有存活角色的中毒层数乘以 value。
// 遍历 target，跳过死亡角色，调用 multiplyPoison(value)。
void multiply_poison(Character&, const std::vector<Character*>& target, int value) {
    for (Character* character : target) {
        if (!character->isAlive()) {
            continue;
        }
        character->multiplyPoison(value);
    }
}

// REVIEW: 消耗目标的全部中毒层数并造成攻击伤害。
// 1. 遍历 target，跳过死亡角色。
// 2. 调用目标的 consumePoison() 清除并获取原有中毒层数。
// 3. 基础伤害为原有中毒层数乘以 value。
// 4. 复用 damage() 对当前目标造成攻击伤害。
void consume_poison_damage(Character& source, const std::vector<Character*>& target, int value) {
    for(Character* character : target)
    {
        if(character == nullptr || !character->isAlive())
        {
            continue;
        }
        int poison = character->consumePoison();
        std::vector<Character*> singleTarget{character};
        damage(source, singleTarget, value * poison);
    }
}

} // namespace game::core::effect