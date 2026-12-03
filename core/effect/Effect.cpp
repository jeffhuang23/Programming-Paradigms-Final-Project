// Effect.cpp

#include <string>
#include <unordered_map>


#include "effect/Effect.h"
#include "effect/EffectType.h"
#include "data/CardDefinition.h"
#include "data/RelicDefinition.h"
#include "data/EnemyDefinition.h"
#include "data/EventDefinition.h"
#include "effect/EffectReg.h"

namespace game::core {
// 辅助构造函数
Effect::Effect(EffectType type, int value, RepeatType repeat, TargetType targets){
    this->type = type;
    this->value = value;
    this->repeat = repeat;
    this->targets = targets;
    this->handler = effect::getHandler(type);
}

// 通过 CardEffectDefinition 构造
// 将字符串类型的字段转换为对应的枚举类型。
Effect::Effect(const CardEffectDefinition& definition){
    static const std::unordered_map<std::string, EffectType> effectTypes = {
        {"damage", EffectType::DAMAGE},
        {"block", EffectType::BLOCK},
        {"heal", EffectType::HEAL},
        {"strength", EffectType::STRENGTH},
        {"poison", EffectType::POISON},
        {"weak", EffectType::WEAK},
        {"vulnerable", EffectType::VULNERABLE},
        {"multiply_poison", EffectType::MULTIPLY_POISON},
        {"consume_poison_damage", EffectType::CONSUME_POISON_DAMAGE},
        {"energy", EffectType::ENERGY},
        {"reduce_energy", EffectType::REDUCE_ENERGY},
        {"draw", EffectType::DRAW},
        {"discard", EffectType::DISCARD},
        {"get_card", EffectType::GET_CARD},
        {"rotate_damage", EffectType::ROTATE_DAMAGE},
        {"infinite_blades", EffectType::INFINITE_BLADES},
        {"generate_lightning", EffectType::GENERATE_LIGHTNING},
        {"generate_frost", EffectType::GENERATE_FROST},
        {"evoke_mark", EffectType::EVOKE_MARK},
        {"static_discharge", EffectType::STATIC_DISCHARGE},
        {"trigger_all_marks", EffectType::TRIGGER_ALL_MARKS},
        {"angry_mood", EffectType::ANGRY_MOOD},
        {"calm_mood", EffectType::CALM_MOOD},
        {"mind_castle", EffectType::MIND_CASTLE},
        {"if_angry_mood_damage", EffectType::IF_ANGRY_MOOD_DAMAGE},
        {"other_mood_damage", EffectType::OTHER_MOOD_DAMAGE},
        {"all_poison", EffectType::ALL_POISON},
        {"random_relic", EffectType::RANDOM_RELIC},
        {"remove_cards", EffectType::REMOVE_CARDS},
        {"heal_proportion", EffectType::HEAL_PROPORTION},
        {"upgrade_random_card", EffectType::UPGRADE_RANDOM_CARD},
        {"add_max_hp", EffectType::ADD_MAX_HP},
        {"random_cards", EffectType::RANDOM_CARDS},
        {"upgrade_selected_card", EffectType::UPGRADE_SELECTED_CARD}
    };
    static const std::unordered_map<std::string, RepeatType> repeatTypes = {
        {"single_time", RepeatType::SINGLE_TIME},
        {"energy_cost", RepeatType::ENERGY_COST},
        {"triple", RepeatType::TRIPLE},
        {"mark_count", RepeatType::MARK_COUNT}
    };

    static const std::unordered_map<std::string, TargetType> targetTypes = {
        {"self", TargetType::SELF},
        {"single_enemy", TargetType::SINGLE_OPPONENT},
        {"all_enemies", TargetType::ALL_OPPONENTS},
        {"random_enemy", TargetType::RANDOM_OPPONENT}
    };

    *this = Effect(
        effectTypes.at(definition.type),
        definition.value,
        repeatTypes.at(definition.repeat),
        targetTypes.at(definition.target)
    );
}

// 通过 RelicEffectDefinition 构造
// repeat 默认为 SINGLE_TIME，trigger 不在本类中处理。
Effect::Effect(const RelicEffectDefinition& definition){
    *this = Effect (CardEffectDefinition{
        definition.type,
        definition.target,
        definition.value,
        "single_time"
    });
}

// 通过 EnemyEffectDefinition 构造
// repeat 默认为 SINGLE_TIME，根据效果类型确定 targets。
Effect::Effect(const EnemyEffectDefinition& definition){
    std::string target;
    if(definition.type == "block" || definition.type == "heal" || definition.type == "strength")
    {
        target = "self";
    }
    else if(definition.type == "all_poison")
    {
        target = "all_enemies";
    }
    else
    {
        target = "single_enemy";
    }
    *this = Effect (CardEffectDefinition{
        definition.type,
        target,
        definition.value,
        "single_time"
    });
}

// 通过 EventOptionEffectDefinition 构造
// repeat 默认为 SINGLE_TIME，targets 默认为 SELF。
Effect::Effect(const EventOptionEffectDefinition& definition){
    *this = Effect (CardEffectDefinition{
        definition.type,
        "self",
        definition.value,
        "single_time"
    });
}

// 升级效果，将value加到this->value中
void Effect::addValue(int value){
    this->value += value;
}

// RECIEW: 使用 handler 执行一次当前效果。
void Effect::execute(
    Character& source,
    const std::vector<Character*>& targets
) const{
    handler(source, targets, value);
}

// REVIEW: 获取效果类型。
EffectType Effect::getType() const{
    return type;
}

// REVIEW: 获取效果目标类型。
TargetType Effect::getTargets() const{
    return targets;
}

// REVIEW: 获取效果重复类型。
RepeatType Effect::getRepeat() const{
    return repeat;
}

int Effect::getValue() const {
    return value;
}
}