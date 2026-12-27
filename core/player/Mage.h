// Mage.h

#ifndef MAGE_H
#define MAGE_H

#include <deque>
#include <optional>

#include "entity/Player.h"

namespace game::core {
enum class MarkType {
    LIGHTNING,
    FROST
};

class Mage : public Player {
private:
    static constexpr int maxMark = 3;
    std::deque<MarkType> marks;
    int staticDischarge = 0;
    int pendingLightning = 0; // 待生成的闪电印记数量

public:
    Mage(const PlayerDefinition& definition, const GameDatabase& database) : Player(definition, database) {
    }

    std::optional<MarkType> generateMark(MarkType markType); // 生成印记，如果有溢出则返回溢出的印记
    std::optional<MarkType> popMark();                       // 返回最旧印记的类型，如果没有印记，则返回nullopt
    virtual void applyDamage(double value) override;         // 结算伤害并记录待生成的闪电印记
    int consumePendingLightning();
    void applyStaticDischarge(int value);         // 记录闪电凝结的数量
    const std::deque<MarkType>& getMarks() const; // 获取当前成员的印记列表
    virtual void initialBattle() override;
    virtual void roundEnd() override;
    int getStaticDischarge() const;
};
} // namespace game::core

#endif // MAGE_H
