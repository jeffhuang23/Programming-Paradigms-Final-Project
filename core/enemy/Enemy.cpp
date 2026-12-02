// Enemy.cpp

#include <vector>

#include "enemy/Enemy.h"
#include "entity/Character.h"
#include "effect/Effect.h"
#include "data/EnemyDefinition.h"

namespace game::core {
// TODO: 根据 EnemyDefinition 构造敌人实例。
// 1. 将普通行动列表中的各组效果转换为 Effect，按顺序存入 actions。
// 2. 若存在狂暴机制，则初始化 threshold 和 enrage。
// 3. 初始行动下标为0，狂暴状态为 false。
Enemy::Enemy(const EnemyDefinition& definition, bool multiplayer)
    : Character(
        definition.id,
        definition.name,
        definition.chinese_name,
        definition.asset,
        multiplayer
            ? definition.multiplayer_hp.value_or(definition.hp)
            : definition.hp
    ){

}

// TODO: 调用 Character::loseHP() 扣除生命值。
// 若敌人存活、尚未狂暴且存在狂暴行动列表，
// 当前生命值不超过最大生命值的 threshold 比例时：
// 1. 使用 enrage 替换 actions。
// 2. 清空 enrage，将 nextActionIndex 重置为0。
// 3. 将 enraged 设置为 true。
void Enemy::loseHP(int value){

}

// TODO: 根据 nextActionIndex 返回当前行动对应的效果列表。
const std::vector<Effect>& Enemy::getCurrentAction() const{

}

// TODO: 将 nextActionIndex 推进至下一项行动，
// 到达行动列表末尾后从头开始循环。
void Enemy::nextAction(){

}

// TODO: 返回当前敌人是否处于狂暴状态。
bool Enemy::isEnraged() const{

}

} // namespace game::core