// Mage.h

#ifndef MAGE
#define MAGE

#include <string>
#include <deque>
#include <vector>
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

public:
    Mage(
        int id,
        std::string name,
        std::string chineseName,
        std::string asset,
        int maxHP,
        const std::vector<int>& cards,
        const std::vector<int>& relics
    ) : Player(id, name, chineseName, asset, maxHP, cards, relics) {
    }
    std::optional<MarkType> generateMark(MarkType markType); // 生成印记，如果有溢出则返回溢出的印记
    std::optional<MarkType> popMark(); // 返回最旧印记的类型，如果没有印记，则返回nullopt
    virtual int applyDamage(double value) override; // 返回要生成闪电印记的数量
    void applyStaticDischarge(int value); // 记录闪电凝结的数量
    const std::deque<MarkType>& getMarks() const; // 获取当前成员的印记列表
};
} // namespace game::core
#endif