// Ironcald.h

#ifndef IRONCALD
#define IRONCALD

#include <string>
#include <vector>

#include "entity/Player.h"

namespace game::core {
class Ironclad : public Player {
public:
    Ironclad(
        int id,
        std::string name,
        std::string chineseName,
        std::string asset,
        int maxHP,
        const std::vector<int>& cards,
        const std::vector<int>& relics
    ) : Player(id, name, chineseName, asset, maxHP, cards, relics) {
    }
};
} // namespace game::core

#endif