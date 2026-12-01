// Player.h

#ifndef PLAYER
#define PLAYER
#include <string>
#include <vector>

#include "entity/Character.h"

namespace game::core {
class Player : public Character {
private:
    int currentEnergy = 3;     // 当前能量
    int nextEnergyPenalty = 0; // 下一轮能量惩罚
    // TODO: 后续直接实例化cards和relics放入vector
    std::vector<int> cards;    // 牌组
    std::vector<int> relics;   // 遗物列表
    int attackTimes = 0;       // 本回合攻击次数
protected:
    Player(
        int id,
        std::string name,
        std::string chineseName,
        std::string asset,
        int maxHP,
        const std::vector<int>& cards,
        const std::vector<int>& relics
    ) : Character(id, name, chineseName, asset, maxHP),
        nextEnergyPenalty(0),
        cards(cards),
        relics(relics) {
    }
};
} // namespace game::core

#endif