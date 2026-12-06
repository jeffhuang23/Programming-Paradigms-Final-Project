// BattleState.h

#ifndef BATTLE_STATE_H
#define BATTLE_STATE_H

#include <vector>

#include "CardState.h"
#include "EnemyState.h"
#include "PlayerState.h"

namespace game::client {
struct BattleState{
    int round;
    std::vector<PlayerState> players;
    std::vector<EnemyState> enemies;
    std::vector<CardState> hand;
    int drawPileSize;
    int discardPileSize;
    int pendingDiscardCount;
};
}

#endif