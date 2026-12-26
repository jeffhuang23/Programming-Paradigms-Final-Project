// Player.h

#ifndef PLAYER_H
#define PLAYER_H

#include <vector>

#include "card/Card.h"
#include "data/GameDatabase.h"
#include "entity/Character.h"
#include "relic/Relic.h"

namespace game::core {
class Player : public Character {
private:
    const GameDatabase& database;
    int currentEnergy = 3;                 // 当前能量
    int nextEnergyPenalty = 0;             // 下一轮能量惩罚
    std::vector<CardInstance> masterDeck;  // 永久牌组
    std::vector<CardInstance> drawPile;    // 抽牌堆
    std::vector<CardInstance> hand;        // 手牌
    std::vector<CardInstance> discardPile; // 弃牌堆
    std::vector<RelicInstance> relics;     // 遗物列表
    std::vector<int> rewardPool;           // 职业卡牌奖励池
    int attackTimes = 0;                   // 本回合攻击次数
    int pendingDiscardCount = 0;           // 等待玩家选择弃置的手牌数量
protected:
    Player(
        const PlayerDefinition& definition,
        const GameDatabase& database
    );

public:
    void applyEnergy(int value);             // 用于增加玩家角色能量
    int getEnergy() const;                   // 获取玩家当前的能量
    void applyEnergyPenalty(int value);      // 将value累加到nextEnergyPenalty中
    void drawCards(int value);               // 从牌堆中抽取value张卡牌
    void discardCards(int value);            // 令玩家丢弃value张卡牌
    int getAttackTimes() const;              // 获取当前回合攻击次数
    void randomRelics(int value);            // 随机获得一个遗物
    void removeCard(int cardIndex);          // 从牌组中移除value张卡
    void upgradeRandomCards(int value);      // 当前玩家升级value张卡牌
    void randomCards(int count);             // 从卡牌奖励池中获取随机卡牌，加入永久牌组
    void upgradeSelectedCard(int cardIndex); // 升级玩家指定的count张牌
    void getCard(int cardId);
    virtual void roundBegin();
    virtual void initialBattle();
    const std::vector<RelicInstance>& getRelics() const;
    const std::vector<CardInstance>& getHand() const;
    CardInstance takeCard(int cardIndex);
    void discardPlayedCard(CardInstance card);
    void consumeEnergy(int value);
    void addAttackTimes();
    virtual void roundEnd();
    void discardCard(int cardIndex);
    int getPendingDiscardCount() const;
    std::vector<int> randomRewardCards(int count) const;
    void addCard(int cardId);
    const std::vector<CardInstance>& getMasterDeck() const;
    int getDrawPileSize() const;
    int getDiscardPileSize() const;
    int getNextEnergyPenalty() const;
};
} // namespace game::core

#endif // PLAYER_H
