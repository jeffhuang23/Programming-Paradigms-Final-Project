// BattleState.h

#ifndef BATTLE_STATE_H
#define BATTLE_STATE_H

#include <vector>

#include "battle/Battle.h"
#include "CardState.h"
#include "EnemyState.h"
#include "PlayerState.h"

namespace game::client {
struct BattleState {
    int round = 0;
    std::vector<PlayerState> players;
    std::vector<EnemyState> enemies;
    std::vector<CardState> hand;
    int drawPileSize = 0;
    int discardPileSize = 0;
    int pendingDiscardCount = 0;
    int localPlayerIndex = 0;
    bool paused = false;
    core::BattleResult result = core::BattleResult::ONGOING;
};
} // namespace game::client

#endif // BATTLE_STATE_H
