// MapDefinition.h

#ifndef MAP_DEFINITION_H
#define MAP_DEFINITION_H

#include <string>
#include <vector>

#include <nlohmann/json.hpp>

namespace game::core {
struct MapDefinition {
    int id = 0;
    std::string type;
    std::vector<int> type_id;
    int column = 0;
    int level = 0;
    std::vector<int> next_id;
};

NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(
    MapDefinition,
    id, type, type_id, column, level, next_id
)
} // namespace game::core

#endif // MAP_DEFINITION_H
