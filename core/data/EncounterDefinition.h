// EncounterDefinition.h

#ifndef ENCOUNTER_DEFINITION_H
#define ENCOUNTER_DEFINITION_H

#include <string>
#include <vector>

#include <nlohmann/json.hpp>

namespace game::core {
struct EncounterDefinition {
    int id = 0;
    std::string name;
    std::vector<std::vector<int>> enemy_group;
};

NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(
    EncounterDefinition,
    id, name, enemy_group
)
} // namespace game::core

#endif // ENCOUNTER_DEFINITION_H
