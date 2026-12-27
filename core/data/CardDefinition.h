// CardDefinition.h

#ifndef CARD_DEFINITION_H
#define CARD_DEFINITION_H

#include <string>
#include <vector>

#include <nlohmann/json.hpp>

namespace game::core {
struct CardEffectDefinition {
    std::string type;
    std::string target;
    int value = 0;
    std::string repeat;
};

NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(
    CardEffectDefinition,
    type, target, value, repeat
)

struct CardUpgradeDefinition {
    int effect_index = 0;
    int value_delta = 0;
    std::string upgrade_description;
};

NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(
    CardUpgradeDefinition,
    effect_index, value_delta, upgrade_description
)

struct CardDefinition {
    int id = 0;
    std::string name;
    int cost = 0;
    std::string cost_type;
    std::string type;
    std::string character;
    std::string description;
    std::vector<CardEffectDefinition> effects;
    CardUpgradeDefinition upgrade;
    std::string asset;
    bool exhaust = false;
};

NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(
    CardDefinition,
    id, name, cost, cost_type, type, character, description, effects, upgrade, asset, exhaust
)
} // namespace game::core

#endif // CARD_DEFINITION_H
