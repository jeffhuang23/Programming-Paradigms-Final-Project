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
public:
    void applyEnergy(int value); // 用于增加玩家角色能量
    int getEnergy() const; // 获取玩家当前的能量
    void applyEnergyPenalty(int value); // 将value累加到nextEnergyPenalty中
    void drawCards(int value); // 从牌堆中抽取value张卡牌
    void discardCards(int value); // 令玩家丢弃value张卡牌
    int getAttackTimes() const; // 获取当前回合攻击次数
    void randomRelics(int value); // 随机获得一个遗物
    void removeCards(int value); // 从牌组中移除value张卡
    void upgradeRandomCards(int value); // 当前玩家升级value张卡牌
    void randomCards(int count); // 从卡牌奖励池中获取随机卡牌，加入永久牌组
    void upgradeSelectedCards(int count); // 升级玩家指定的count张牌
    void getCard(int cardId);
};
} // namespace game::core

#endif