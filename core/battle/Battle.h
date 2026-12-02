#ifndef BATTLE
#define BATTLE

#include <vector>

#include "entity/Player.h"
#include "enemy/Enemy.h"
#include "relic/Relic.h"

namespace game::core {
class Battle {
private:
    std::vector<Player*> players;
    std::vector<Enemy> enemies;
    std::vector<bool> playerIsEnd;
    void roundBegin();
    void triggerRelics(Player& player, RelicTrigger trigger, int targetIndex);

public:
    Battle(const std::vector<Player*>& players, const std::vector<Enemy>& enemies);
    void startBattle();
    void playCard(int playerIndex, int cardIndex, int targetIndex = -1);
    void endTurn(int playerIndex);
    void executeEffect(
        Character& source,
        const Effect& effect,
        int targetIndex = -1,
        int energySpent = 0
    );
};
} // namespace game::core
#endif