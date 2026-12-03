// Relic.cpp

#include "relic/Relic.h"

namespace game::core {

// TODO: 根据 RelicDefinition 构造运行时遗物实例。
// 初始化各基本属性，转换遗物效果的触发条件，
// 构造对应的 Effect 并按原有顺序存入 effects。
RelicInstance::RelicInstance(const RelicDefinition& definition){

}

// 获取遗物的效果列表。
const std::vector<RelicEffect>& RelicInstance::getEffects() const{
    return effects;
}

int RelicInstance::getId() const{
    return id;
}
}