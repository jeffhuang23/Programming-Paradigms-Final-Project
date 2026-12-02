#ifndef BATTLE
#define BATTLE

#include <vector>

#include "entity/Player.h"
#include "enemy/Enemy.h"

namespace game::core {
class Battle {
private:
    std::vector<Player*> players;
    std::vector<Enemy> enemies;
    std::vector<bool> playerIsEnd;
    void roundBegin();

public:
    Battle(const std::vector<Player*>& players, const std::vector<Enemy>& enemies);
    void startBattle();
    void playCard(int playerIndex, int cardIndex, int targetIndex);
    void endTurn(int playerIndex);
};
} // namespace game::core
#endif