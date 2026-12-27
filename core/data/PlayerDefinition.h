// PlayerDefinition.h

#ifndef PLAYER_DEFINITION_H
#define PLAYER_DEFINITION_H

#include <optional>
#include <string>
#include <vector>

#include <nlohmann/json.hpp>

namespace game::core {
struct PlayerStartingDeckDefinition {
    int card_id = 0;
    int count = 0;
};

NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(
    PlayerStartingDeckDefinition,
    card_id, count
)

struct PlayerMarkEffectDefinition {
    std::string type;
    int value = 0;
    std::string target;
};

NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(
    PlayerMarkEffectDefinition,
    type, value, target
)

struct PlayerMarkDefinition {
    std::string type;
    PlayerMarkEffectDefinition passive;
    PlayerMarkEffectDefinition evoke;
};

NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(
    PlayerMarkDefinition,
    type, passive, evoke
)

struct PlayerAngryMechanismDefinition {
    int damage_multiplier = 0;
};

NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(
    PlayerAngryMechanismDefinition,
    damage_multiplier
)

struct PlayerCalmMechanismDefinition {
    int exit_energy = 0;
};

NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(
    PlayerCalmMechanismDefinition,
    exit_energy
)

struct PlayerMechanismDefinition {
    std::optional<int> poison_bonus;
    std::optional<int> max_marks;
    std::optional<std::vector<PlayerMarkDefinition>> marks;
    std::optional<PlayerAngryMechanismDefinition> angry;
    std::optional<PlayerCalmMechanismDefinition> calm;
};

NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(
    PlayerMechanismDefinition,
    poison_bonus, max_marks, marks, angry, calm
)

struct PlayerDefinition {
    int id = 0;
    std::string name;
    std::string chinese_name;
    int max_hp = 0;
    int base_energy = 0;
    int initial_relic = 0;
    std::string asset;
    std::vector<PlayerStartingDeckDefinition> starting_deck;
    PlayerMechanismDefinition mechanism;
    std::vector<int> reward_pool;
};

NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(
    PlayerDefinition,
    id, name, chinese_name, max_hp, base_energy, initial_relic, asset, starting_deck, mechanism, reward_pool
)
} // namespace game::core

#endif // PLAYER_DEFINITION_H
