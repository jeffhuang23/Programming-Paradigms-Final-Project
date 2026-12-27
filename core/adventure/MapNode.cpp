// MapNode.cpp

#include <cstddef>
#include <random>

#include "adventure/MapNode.h"
#include "utils/Random.h"

namespace game::core {

// 根据 MapDefinition 构造地图节点。
// 1. 初始化 id、typeID、column、level 和 nextID。
// 2. 将 definition.type 转换为对应的 MapNodeType
MapNode::MapNode(const MapDefinition& definition)
    : id(definition.id),
      type(definition.type == "encounter" ? MapNodeType::ENCOUNTER : MapNodeType::EVENT),
      typeID(definition.type_id),
      column(definition.column),
      level(definition.level),
      nextID(definition.next_id) {
}

// 使用 random::engine 从 typeID 中等概率随机选择一个 ID。
int MapNode::randomTypeID() const {
    std::uniform_int_distribution<std::size_t> dist(0, typeID.size() - 1);
    return typeID[dist(random::engine)];
}

// 获取当前地图节点的类型。
MapNodeType MapNode::getType() const {
    return type;
}

// 获取当前地图节点的 ID。
int MapNode::getID() const {
    return id;
}

// 获取当前地图节点所在的层级。
int MapNode::getLevel() const {
    return level;
}

// 获取当前节点可到达的下一层节点 ID 列表。
const std::vector<int>& MapNode::getNextID() const {
    return nextID;
}

int MapNode::getColumn() const {
    return column;
}

const std::vector<int>& MapNode::getTypeID() const {
    return typeID;
}

} // namespace game::core
