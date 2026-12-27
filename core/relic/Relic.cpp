// Relic.cpp

#include <string>
#include <unordered_map>

#include "relic/Relic.h"

namespace game::core {

// 根据 RelicDefinition 构造运行时遗物实例。
// 初始化各基本属性，转换遗物效果的触发条件，
// 构造对应的 Effect 并按原有顺序存入 effects。
RelicInstance::RelicInstance(const RelicDefinition& definition) {
    this->id = definition.id;
    this->name = definition.name;
    this->description = definition.description;
    this->asset = definition.asset;
    static const std::unordered_map<std::string, RelicTrigger> triggerTypes = {
        {"battle_win", RelicTrigger::BATTLE_WIN},
        {"battle_start", RelicTrigger::BATTLE_START},
        {"third_attack", RelicTrigger::THIRD_ATTACK},
        {"turn_end_without_attack", RelicTrigger::TURN_END_WITHOUT_ATTACK}
    };
    for (const RelicEffectDefinition& effectDefinition : definition.effects) {
        effects.push_back(RelicEffect{triggerTypes.at(effectDefinition.trigger), Effect(effectDefinition)});
    }
}

// 获取遗物的效果列表。
const std::vector<RelicEffect>& RelicInstance::getEffects() const {
    return effects;
}

int RelicInstance::getId() const {
    return id;
}

const std::string& RelicInstance::getName() const {
    return name;
}

const std::string& RelicInstance::getDescription() const {
    return description;
}

const std::string& RelicInstance::getAsset() const {
    return asset;
}

} // namespace game::core
