// EnemyDefinition.h

#ifndef ENEMY_DEFINITION_H
#define ENEMY_DEFINITION_H

#include <optional>
#include <string>
#include <vector>

#include <nlohmann/json.hpp>

namespace game::core {
struct EnemyEffectDefinition {
    std::string type;
    int value = 0;
};

NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(
    EnemyEffectDefinition,
    type, value
)

struct EnemyActionDefinition {
    bool warning = false;
    std::vector<EnemyEffectDefinition> effects;
};

NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(
    EnemyActionDefinition,
    warning, effects
)

struct EnemyActionModeDefinition {
    std::string type;
    std::vector<EnemyActionDefinition> actions;
    std::optional<double> threshold;
    std::optional<std::vector<EnemyActionDefinition>> enraged_action;
};

NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(
    EnemyActionModeDefinition,
    type, actions, threshold, enraged_action
)

struct EnemyDefinition {
    int id = 0;
    std::string name;
    std::string chinese_name;
    int hp = 0;
    std::optional<int> multiplayer_hp;
    std::string type;
    std::string asset;
    EnemyActionModeDefinition actions_mode;
};

NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(
    EnemyDefinition,
    id, name, chinese_name, hp, multiplayer_hp, type, asset, actions_mode
)
} // namespace game::core

#endif // ENEMY_DEFINITION_H
