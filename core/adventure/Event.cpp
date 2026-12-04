// Event.cpp

#include "adventure/Event.h"
#include "effect/EffectType.h"

namespace game::core {

// 根据 EventOptionDefinition 构造事件选项。
// 1. 使用 definition.option_name 初始化 name。
// 2. 遍历 definition.effects，构造对应的 Effect 对象，按顺序存入 effects。
EventOption::EventOption(const EventOptionDefinition& definition)
    : name(definition.option_name) {
    for (const EventOptionEffectDefinition& effectDef : definition.effects) {
        effects.emplace_back(effectDef);
    }
}

// 执行当前事件选项。
// 1. 按顺序遍历 effects。
// 2. 调用每个 Effect 的 execute()，source 和 target 均为 player。
// 对于 DAMAGE 类型的事件效果，直接调用 player.loseHP()，不经过战斗伤害修正及护盾结算。
void EventOption::execute(Player& player, int cardIndex) const {
    for (const Effect& eventEffect : effects) {
        if (eventEffect.getType() == EffectType::DAMAGE) {
            player.loseHP(eventEffect.getValue());
        }
        else if (eventEffect.getType() == EffectType::UPGRADE_SELECTED_CARD) {
            player.upgradeSelectedCard(cardIndex);
        }
        else if (eventEffect.getType() == EffectType::REMOVE_CARDS) {
            player.removeCard(cardIndex);
        }
        else {
            eventEffect.execute(player, {&player});
        }
    }
}

// 根据 EventDefinition 构造事件实例。
// 1. 初始化 name 和 description。
// 2. 遍历 definition.options，构造对应的 EventOption 对象，按顺序存入 options。
Event::Event(const EventDefinition& definition)
    : name(definition.name), description(definition.description) {
    for (const EventOptionDefinition& optionDef : definition.options) {
        options.emplace_back(optionDef);
    }
}

void Event::selectOption(Player& player, int optionIndex, int cardIndex) const {
    options[optionIndex].execute(player, cardIndex);
}

const std::string& EventOption::getName() const {
    return name;
}

const std::vector<Effect>& EventOption::getEffects() const {
    return effects;
}

const std::string& Event::getName() const {
    return name;
}

const std::string& Event::getDescription() const {
    return description;
}

const std::vector<EventOption>& Event::getOptions() const {
    return options;
}

} // namespace game::core
