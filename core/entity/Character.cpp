// Character.cpp

#include <algorithm>
#include <cmath>

#include "entity/Character.h"
#include "utils/Logger.h"

namespace game::core {
// 对角色施加攻击伤害。
// 1. 若当前易伤层数大于0，则 value 乘以1.5。
// 2. 将修正后的伤害向下取整，最低为0。
// 3. 优先扣除护盾，剩余伤害通过 loseHP() 扣除生命值。
void Character::applyDamage(double value) {
    if (vulnerable > 0) {
        value *= 1.5;
    }
    int finalDamage = std::max(0, static_cast<int>(std::floor(value)));
    logger::log->debug("[Character] {} (id={}) receives damage: damage={}, block={}", getName(), getId(), finalDamage, block);
    if (block >= finalDamage) {
        block -= finalDamage;
    }
    else {
        int remainingDamage = finalDamage - block;
        block = 0;
        loseHP(remainingDamage);
    }
}

// 为角色增加value点护盾
void Character::applyBlock(int value) {
    block += value;
    logger::log->debug("[Character] {} (id={}) Block: delta={}, current={}", getName(), getId(), value, block);
}

// 为存活角色恢复 value 点生命值。
// 恢复后的 currentHP 不得超过 maxHP。
void Character::applyHeal(int value) {
    if (!isAlive()) {
        return;
    }
    const int oldHP = currentHP;
    currentHP = std::min(maxHP, currentHP + value);
    logger::log->debug("[Character] {} (id={}) healed: HP {} -> {}", getName(), getId(), oldHP, currentHP);
}

// 直接扣除 value 点生命值，不经过护盾及伤害修正。注意校验 currentHP 非负。
void Character::loseHP(int value) {
    const int oldHP = currentHP;
    currentHP = std::max(0, currentHP - value);
    logger::log->debug("[Character] {} (id={}) lost HP: {} -> {}", getName(), getId(), oldHP, currentHP);
}

// 为角色增加value点力量
void Character::applyStrength(int value) {
    strength += value;
    logger::log->debug("[Character] {} (id={}) Strength: delta={}, current={}", getName(), getId(), value, strength);
}

// 为角色增加value点虚弱
void Character::applyWeak(int value) {
    weak += value;
    logger::log->debug("[Character] {} (id={}) Weak: delta={}, current={}", getName(), getId(), value, weak);
}

// 为角色增加value点易伤
void Character::applyVulnerable(int value) {
    vulnerable += value;
    logger::log->debug("[Character] {} (id={}) Vulnerable: delta={}, current={}", getName(), getId(), value, vulnerable);
}

// 当前中毒层数乘以value
void Character::multiplyPoison(int value) {
    poison *= value;
    logger::log->debug("[Character] {} (id={}) Poison multiplied by {}: current={}", getName(), getId(), value, poison);
}

// 清除当前角色的中毒层数，并返回清零之前的中毒层数
int Character::consumePoison() {
    int previousPoison = poison;
    poison = 0;
    logger::log->debug("[Character] {} (id={}) consumed {} poison", getName(), getId(), previousPoison);
    return previousPoison;
}

// 获取当前对象的中文名称
const std::string& Character::getName() const {
    return chineseName;
}

// 获取当前对象的资源路径
const std::string& Character::getAsset() const {
    return asset;
}

// 获取当前对象的力量值
int Character::getStrength() const {
    return strength;
}

// 获取当前对象的虚弱值
int Character::getWeak() const {
    return weak;
}

// 获取当前角色是否存活
bool Character::isAlive() const {
    return currentHP > 0;
}

// 虚函数，获取角色施加中毒时的额外层数，默认返回0
int Character::getPoisonBonus() const {
    return 0;
}

// 对当前角色施加value点中毒
void Character::applyPoison(int value) {
    poison += value;
    logger::log->debug("[Character] {} (id={}) Poison: delta={}, current={}", getName(), getId(), value, poison);
}

// 获取角色最大血量
int Character::getMaxHP() const {
    return maxHP;
}

// 将 maxHP 和 currentHP 同时增加 value。
void Character::applyMaxHP(int value) {
    maxHP += value;
    currentHP += value;
    logger::log->debug("[Character] {} (id={}) Max HP: delta={}, maxHP={}, HP={}", getName(), getId(), value, maxHP, currentHP);
}

// 获取角色当前血量
int Character::getCurrentHP() const {
    return currentHP;
}

// 清除护盾
void Character::clearBlock() {
    logger::log->debug("[Character] {} (id={}) cleared block: {}", getName(), getId(), block);
    block = 0;
}

// 清零 strength、weak、poison、vulnerable 和 block。
// 保留当前生命值及最大生命值。
void Character::resetBattleStatus() {
    strength = 0;
    weak = 0;
    poison = 0;
    vulnerable = 0;
    block = 0;
}

// 将虚弱和易伤层数分别减少1，最低为0。
void Character::decayStatus() {
    weak = std::max(0, weak - 1);
    vulnerable = std::max(0, vulnerable - 1);
    logger::log->debug("[Character] {} (id={}) status decayed: weak={}, vulnerable={}", getName(), getId(), weak, vulnerable);
}

// 结算当前角色的中毒效果。
// 1. 若角色存活且中毒层数大于0，
//    调用 loseHP() 扣除等同于当前中毒层数的生命值。
// 2. 将中毒层数减少1。
// 中毒伤害无视护盾及其他伤害修正。
void Character::settlePoison() {
    if (isAlive() && poison > 0) {
        loseHP(poison);
        --poison;
        logger::log->debug("[Character] {} (id={}) poison settled: remaining={}", getName(), getId(), poison);
    }
}

int Character::getId() const {
    return id;
}

int Character::getBlock() const {
    return block;
}

int Character::getPoison() const {
    return poison;
}

int Character::getVulnerable() const {
    return vulnerable;
}

} // namespace game::core
