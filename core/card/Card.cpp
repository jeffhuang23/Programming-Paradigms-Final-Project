// Card.cpp

#include <optional>

#include "card/Card.h"
#include "data/CardDefinition.h"

namespace game::core {
// 根据 CardDefinition 构造运行时卡牌实例。
// 1. 初始化 id、name、description、asset、cost、exhaust 等基本属性。
// 2. 将 type 和 cost_type 转换为对应的枚举类型。
// 3. 遍历 definition.effects，构造对应的 Effect 对象，按原有顺序存入 effects。
// 4. 若 definition.upgrade.effect_index 不为 -1，则根据升级信息构造 CardUpgrade 对象并存入 upgrade，否则令 upgrade 为 std::nullopt。
// 5. 初始 upgraded 为 false。
CardInstance::CardInstance(const CardDefinition& definition)
    : id(definition.id),
      name(definition.name),
      cost(definition.cost),
      costType(definition.cost_type == "all_energy" ? CostType::ALL_ENERGY : CostType::FIXED),
      cardType(definition.type == "attack" ? CardType::ATTACK : CardType::SKILL),
      description(definition.description),
      asset(definition.asset),
      exhaust(definition.exhaust),
      upgraded(false) {
    for (const CardEffectDefinition& effectDef : definition.effects) {
        effects.emplace_back(effectDef);
    }
    if (definition.upgrade.effect_index != -1) {
        CardUpgrade cardUpgrade;
        cardUpgrade.effectIndex = definition.upgrade.effect_index;
        cardUpgrade.valueDelta = definition.upgrade.value_delta;
        cardUpgrade.upgradeDescription = definition.upgrade.upgrade_description;
        upgrade = cardUpgrade;
    }
    else {
        upgrade = std::nullopt;
    }
}

// 判断当前卡牌是否可以升级。
// 当 upgrade 存在且 upgraded 为 false 时返回 true，否则返回 false。
bool CardInstance::canUpgrade() const {
    return upgrade.has_value() && !upgraded;
}

// 对当前卡牌进行升级。
// 1. 调用 canUpgrade()，若不满足升级条件则直接返回。
// 2. 将 effects 中下标为 upgrade->effectIndex 的 Effect 的value 增加 upgrade->valueDelta。
// 3. 将 description 替换为 upgrade->upgradeDescription。
// 4. 在 name 末尾添加 "+"。
// 5. 将 upgraded 设置为 true，保留原有 upgrade 信息。
void CardInstance::cardUpgrade() {
    if (!canUpgrade()) {
        return;
    }
    effects[upgrade->effectIndex].addValue(upgrade->valueDelta);
    description = upgrade->upgradeDescription;
    name += "+";
    upgraded = true;
}

// 获取卡牌的基础费用。
int CardInstance::getCost() const {
    return cost;
}

// 获取卡牌的费用类型。
CostType CardInstance::getCostType() const {
    return costType;
}

// 获取卡牌类型。
CardType CardInstance::getCardType() const {
    return cardType;
}

// 获取卡牌的效果列表。
const std::vector<Effect>& CardInstance::getEffects() const {
    return effects;
}

// 判断卡牌打出后是否消耗。
bool CardInstance::shouldExhaust() const {
    return exhaust;
}

int CardInstance::getId() const {
    return id;
}

const std::string& CardInstance::getName() const {
    return name;
}

const std::string& CardInstance::getDescription() const {
    return description;
}

const std::string& CardInstance::getAsset() const {
    return asset;
}

bool CardInstance::isUpgraded() const {
    return upgraded;
}

} // namespace game::core
