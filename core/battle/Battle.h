#ifndef BATTLE
#define BATTLE

#include <vector>

#include "entity/Player.h"
#include "enemy/Enemy.h"
#include "relic/Relic.h"

namespace game::core {
enum class BattleResult{
    ONGOING,
    WIN,
    LOSE
};

class Battle {
private:
    std::vector<Player*> players;
    std::vector<Enemy> enemies;
    std::vector<bool> playerIsEnd;
    BattleResult result = BattleResult::ONGOING;

    void roundBegin();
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
    void playCard(int playerIndex, int cardIndex, int targetIndex = -1);
    void discardCard(int playerIndex, int cardIndex);
    void endTurn(int playerIndex);
    BattleResult getResult() const;
};
} // namespace game::core
#endif