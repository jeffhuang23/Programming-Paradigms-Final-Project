// RelicDefinition.h

#ifndef RELICS_DEFINITION
#define RELICS_DEFINITION

#include <string>
#include <vector>

#include <nlohmann/json.hpp>

namespace game::core {
struct RelicEffectDefinition {
    std::string trigger;
    std::string type;
    std::string target;
    int value = 0;
};

NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(
    RelicEffectDefinition,
    trigger, type, target, value
)

struct RelicDefinition {
    int id = 0;
    std::string name;
    std::string description;
    std::string asset;
    std::vector<RelicEffectDefinition> effects;
};

NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(
    RelicDefinition,
    id, name, description, asset, effects
)
} // namespace game::core

#endif