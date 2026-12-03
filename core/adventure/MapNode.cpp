// MapNode.cpp

#include "adventure/MapNode.h"
#include "utils/Random.h"

namespace game::core {

// TODO: 根据 MapDefinition 构造地图节点。
// 1. 初始化 id、typeID、column、level 和 nextID。
// 2. 将 definition.type 转换为对应的 MapNodeType
MapNode::MapNode(const MapDefinition& definition) {

}

// TODO: 使用 random::engine 从 typeID 中等概率随机选择一个 ID。
int MapNode::randomTypeID() const {

}

// TODO: 获取当前地图节点的类型。
MapNodeType MapNode::getType() const {

}

// TODO: 获取当前地图节点的 ID。
int MapNode::getID() const {

}

// TODO: 获取当前地图节点所在的层级。
int MapNode::getLevel() const {

}

// TODO: 获取当前节点可到达的下一层节点 ID 列表。
const std::vector<int>& MapNode::getNextID() const {

}

} // namespace game::core