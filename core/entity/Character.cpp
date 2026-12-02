// Character.cpp

#include "entity/Character.h"

namespace game::core {
// TODO:  对角色施加攻击伤害。
// 1. 若当前易伤层数大于0，则 value 乘以1.5。
// 2. 将修正后的伤害向下取整，最低为0。
// 3. 优先扣除护盾，剩余伤害通过 loseHP() 扣除生命值。
// 4. 返回0，表示不需要生成闪电印记。
int Character::applyDamage(double value){

}

// TODO:  为角色增加value点护盾
void Character::applyBlock(int value){

}

// TODO:  为存活角色恢复 value 点生命值。
// 恢复后的 currentHP 不得超过 maxHP，value 非正时不进行操作。
void Character::applyHeal(int value){

}

// TODO:  直接扣除 value 点生命值，不经过护盾及伤害修正。注意校验 currentHP 非负。
void Character::loseHP(int value) {

}

// TODO: 为角色增加value点力量
void Character::applyStrength(int value){

}

// TODO: 为角色增加value点虚弱
void Character::applyWeak(int value){

}

// TODO: 为角色增加value点易伤
void Character::applyVulnerable(int value){

}

// TODO: 当前中毒层数乘以value
void Character::multiplyPoison(int value){

}

// TODO: 清除当前角色的中毒层数，并返回清楚之前的中毒层数
int Character::consumePoison(){

}

// TODO: 获取当前对象的中文名称
inline const std::string& Character::getName() const{

}

// TODO: 获取当前对象的资源路径
inline const std::string& Character::getAsset() const{

}

// TODO: 获取当前对象的力量值
inline int Character::getStrength() const{

}

// TODO: 获取当前对象的虚弱值
inline int Character::getWeak() const{

}

// TODO: 获取当前角色是否存活
bool Character::isAlive() const{

}   

// TODO: 虚函数，获取角色施加中毒时的额外层数，默认返回0
int Character::getPoisonBonus() const{

}

// TODO: 对当前角色施加value点中毒
void Character::applyPoison(int value){

}

// TODO: 获取角色最大血量
int Character::getMaxHP() const{

}

// TODO: 将 maxHP 和 currentHP 同时增加 value。
void Character::applyMaxHP(int value){

}
} // namespace game::core