// Silent.h

#ifndef SILENT
#define SILENT

#include <string>
#include <vector>

#include "entity/Player.h"

namespace game::core {
class Silent : public Player {
private:
    int infiniteBlade = false;

public:
    Silent(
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