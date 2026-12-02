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
    virtual int getPoisonBonus() const override; // 重载函数，静默猎手额外有一层中毒
    void applyInfiniteBlade(int value); //将 value 累加至 infiniteBlade
    
};
} // namespace game::core
#endif