// Mage.cpp

#include <deque>
#include <optional>

#include "player/Mage.h"
#include "utils/Logger.h"

namespace game::core {
// 生成一个指定类型的元素印记。
// 1. 若印记数量未达到 maxMark，则添加新印记并返回 std::nullopt。
// 2. 若印记数量已达到 maxMark，则调用 popMark() 移除最旧印记，添加新印记，并返回被移除的印记类型。
// 本函数只维护印记队列，不执行印记效果。
std::optional<MarkType> Mage::generateMark(MarkType markType) {
    if (marks.size() < maxMark) {
        marks.push_back(markType);
        logger::log->debug("[Mage] Generated mark {}: count={}", static_cast<int>(markType), marks.size());
        return std::nullopt;
    }
    std::optional<MarkType> oldMark = popMark();
    marks.push_back(markType);
    logger::log->debug("[Mage] Generated mark {} after removing oldest: count={}", static_cast<int>(markType), marks.size());
    return oldMark;
}

// 移除并返回最早生成的印记。若印记队列为空，则返回 std::nullopt。
std::optional<MarkType> Mage::popMark() {
    if (marks.empty()) {
        return std::nullopt;
    }
    MarkType oldMark = marks.front();
    marks.pop_front();
    logger::log->debug("[Mage] Removed mark {}: count={}", static_cast<int>(oldMark), marks.size());
    return oldMark;
}

// 重写魔法师的攻击伤害结算函数。
// 1. 调用 Character::applyDamage(value) 完成伤害结算。
// 2. 若受到正数攻击伤害且角色仍然存活，累加待生成的闪电印记数量。
// 即使伤害被护盾完全抵消，也触发静电释放。
void Mage::applyDamage(double value) {
    Character::applyDamage(value);
    if (isAlive() && value > 0) {
        pendingLightning += staticDischarge;
    }
}

// 获取 pendingLightning 的当前值，将其清零并返回清零前的值。
int Mage::consumePendingLightning() {
    int oldPendingLightning = pendingLightning;
    pendingLightning = 0;
    return oldPendingLightning;
}

// 将 value 累加至 staticDischarge，表示本回合每次受到攻击时生成的闪电印记数量。
void Mage::applyStaticDischarge(int value) {
    staticDischarge += value;
    logger::log->debug("[Mage] Static discharge: delta={}, current={}", value, staticDischarge);
}

// 获取当前成员的印记列表
const std::deque<MarkType>& Mage::getMarks() const {
    return marks;
}

// 调用 Player::initialBattle()，
// 清空元素印记，清零静电释放层数及 pendingLightning。
void Mage::initialBattle() {
    Player::initialBattle();
    marks.clear();
    staticDischarge = 0;
    pendingLightning = 0;
}

// 调用 Player::roundEnd()，
// 清零本回合的静电释放层数。
void Mage::roundEnd() {
    Player::roundEnd();
    staticDischarge = 0;
}

int Mage::getStaticDischarge() const {
    return staticDischarge;
}

} // namespace game::core
