// Effect.cpp

#include "effect/Effect.h"
#include "effect/EffectType.h"
#include "data/CardDefinition.h"
#include "data/RelicDefinition.h"
#include "data/EnemyDefinition.h"
#include "data/EventDefinition.h"

namespace game::core {
// TODO: 辅助构造函数
Effect::Effect(EffectType type, int value, RepeatType repeat, TargetType targets){

}

// TODO： 通过 CardEffectDefinition 构造
// 将字符串类型的字段转换为对应的枚举类型。
Effect::Effect(const CardEffectDefinition& definition){

}

// TODO： 通过 RelicEffectDefinition 构造
// repeat 默认为 SINGLE_TIME，trigger 不在本类中处理。
Effect::Effect(const RelicEffectDefinition& definition){

}

// TODO： 通过 EnemyEffectDefinition 构造
// repeat 默认为 SINGLE_TIME，根据效果类型确定 targets。
Effect::Effect(const EnemyEffectDefinition& definition){

}

// TODO： 通过 EventOptionEffectDefinition 构造
// repeat 默认为 SINGLE_TIME，targets 默认为 SELF。
Effect::Effect(const EventOptionEffectDefinition& definition){

}

// TODO: 升级效果，将value加到this->value中
void Effect::addValue(int value){

}

// TODO: 使用 handler 执行一次当前效果。
void Effect::execute(
    Character& source,
    const std::vector<Character*>& targets
) const{

}

// TODO: 获取效果类型。
EffectType Effect::getType() const{

}

// TODO: 获取效果目标类型。
TargetType Effect::getTargets() const{

}

// TODO: 获取效果重复类型。
RepeatType Effect::getRepeat() const{

}

int Effect::getValue() const {
    return value;
}
}