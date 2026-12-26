// EventDefinition.h

#ifndef EVENT_DEFINITION_H
#define EVENT_DEFINITION_H

#include <string>
#include <vector>

#include <nlohmann/json.hpp>

namespace game::core {
struct EventOptionEffectDefinition {
    std::string type;
    int value = 0;
};

NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(
    EventOptionEffectDefinition,
    type, value
)

struct EventOptionDefinition {
    std::string option_name;
    std::vector<EventOptionEffectDefinition> effects;
};

NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(
    EventOptionDefinition,
    option_name, effects
)

struct EventDefinition {
    int id = 0;
    std::string name;
    std::string description;
    std::vector<EventOptionDefinition> options;
};

NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(
    EventDefinition,
    id, name, description, options
)
} // namespace game::core

#endif // EVENT_DEFINITION_H
