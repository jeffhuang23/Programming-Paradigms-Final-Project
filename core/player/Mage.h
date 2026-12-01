// Mage.h

#ifndef MAGE
#define MAGE

#include <string>
#include <deque>
#include <vector>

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
    int staticDischarge  = 0;

public:
    Mage(
        int id,
        std::string name,
        std::string chineseName,
        std::string asset,
        int maxHP,
        const std::vector<int>& cards,
        const std::vector<int>& relics
    ) : Player(id, name, chineseName, asset, maxHP, cards, relics){
    }
};
} // namespace game::core
#endif