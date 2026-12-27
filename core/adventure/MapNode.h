// MapNode.h

#ifndef MAP_NODE_H
#define MAP_NODE_H

#include <vector>

#include "data/MapDefinition.h"

namespace game::core {

enum class MapNodeType {
    ENCOUNTER,
    EVENT
};

class MapNode {
private:
    int id;
    MapNodeType type;
    std::vector<int> typeID;
    int column;
    int level;
    std::vector<int> nextID;

public:
    MapNode(const MapDefinition& definition);
    int randomTypeID() const;
    MapNodeType getType() const;
    int getID() const;
    int getLevel() const;
    const std::vector<int>& getNextID() const;
    int getColumn() const;
    const std::vector<int>& getTypeID() const;
};

} // namespace game::core

#endif // MAP_NODE_H
