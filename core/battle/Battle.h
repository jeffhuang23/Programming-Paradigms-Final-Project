// Battle.h

#ifndef BATTLE_H
#define BATTLE_H

#include <vector>

#include "enemy/Enemy.h"
#include "entity/Player.h"
#include "relic/Relic.h"

namespace game::core {
enum class BattleResult {
    ONGOING,
    WIN,
    LOSE
};

class Battle {
private:
    std::vector<Player*> players;
    std::vector<Enemy> enemies;
    std::vector<bool> playerIsEnd;
    std::vector<int> enemyTargetIndices; // 与 enemies 一一对应，-1 表示无目标
    int round = 0;
    BattleResult result = BattleResult::ONGOING;

    void roundBegin();
    void refreshEnemyTargets();
    void triggerRelics(Player& player, RelicTrigger trigger, int targetIndex = -1);
    void executeEffect(Character& source, const Effect& effect, int targetIndex = -1, int energySpent = 0);
    void resolveReactions();
    void enemyTurn();
    void roundEnd();
    BattleResult checkBattleResult();
    void finishBattle();

public:
    Battle(const std::vector<Player*>& players, const std::vector<Enemy>& enemies);
    void startBattle();
    bool playCard(int playerIndex, int cardIndex, int targetIndex = -1);
    bool discardCard(int playerIndex, int cardIndex);
    bool endTurn(int playerIndex);
    BattleResult getResult() const;
    int getRound() const;
    int getEnemyTargetIndex(int enemyIndex) const;
    int getPlayerCount() const;
    const Player& getPlayer(int playerIndex) const;
    const std::vector<Enemy>& getEnemies() const;
    bool isPlayerEnd(int playerIndex) const;
};
} // namespace game::core

#endif // BATTLE_H
