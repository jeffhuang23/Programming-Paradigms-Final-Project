// MapNodeState.h

#ifndef MAP_NODE_STATE_H
#define MAP_NODE_STATE_H

#include <vector>

#include "adventure/MapNode.h"

namespace game::client {
struct MapNodeState {
    int id;
    int level;
    int column;
    core::MapNodeType type;
    std::vector<int> nextNodes;
    bool isAvailable = false;
    bool isCurrent = false;

    MapNodeState(const core::MapNode& node, bool isAvailable = false, bool isCurrent = false)
        : id(node.getID()),
          level(node.getLevel()),
          column(node.getColumn()),
          type(node.getType()),
          nextNodes(node.getNextID()),
          isAvailable(isAvailable),
          isCurrent(isCurrent) {
    }
};
} // namespace game::client

#endif // MAP_NODE_STATE_H
