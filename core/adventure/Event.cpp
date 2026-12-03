// Event.cpp

#include "adventure/Event.h"

namespace game::core {

// TODO: 根据 EventOptionDefinition 构造事件选项。
// 1. 使用 definition.option_name 初始化 name。
// 2. 遍历 definition.effects，构造对应的 Effect 对象，按顺序存入 effects。
EventOption::EventOption(const EventOptionDefinition& definition) {

}

// TODO: 执行当前事件选项。
// 1. 按顺序遍历 effects。
// 2. 调用每个 Effect 的 execute()，source 和 target 均为 player。
void EventOption::execute(Player& player) const {

}

// TODO: 根据 EventDefinition 构造事件实例。
// 1. 初始化 id、name 和 description。
// 2. 遍历 definition.options，构造对应的 EventOption 对象，按顺序存入 options。
Event::Event(const EventDefinition& definition) {

}

// TODO: 调用 options[optionIndex] 的 execute()。
void Event::selectOption(Player& player, int optionIndex) const {

}

} // namespace game::core