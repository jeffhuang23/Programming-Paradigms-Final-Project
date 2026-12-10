// LocalBattleViewModel.cpp

#include "viewmodel/LocalBattleViewModel.h"
#include "adventure/Adventure.h"
#include "viewmodel/state/CardState.h"
#include "viewmodel/state/EnemyState.h"
#include "viewmodel/state/BattleState.h"

#include <algorithm>
#include <iterator>
namespace game::client {
LocalBattleViewModel::LocalBattleViewModel(core::Adventure& adventure) : adventure(adventure) {
}

// 调用者需要保证此时正处在战斗状态
BattleState LocalBattleViewModel::getBattleState() const {
    BattleState state;
    state.round = adventure.getBattle()->getRound();
    for (int i = 0; i < adventure.getBattle()->getPlayerCount(); ++i) {
        state.players.emplace_back(adventure.getBattle()->getPlayer(i));
        state.players.back().isEnd = adventure.getBattle()->isPlayerEnd(i);
    }
    std::transform(
        adventure.getBattle()->getEnemies().begin(),
        adventure.getBattle()->getEnemies().end(),
        std::back_inserter(state.enemies),
        [](const auto& enemy) {
            return EnemyState(enemy);
        }
    );
    std::transform(
        adventure.getBattle()->getPlayer(0).getHand().begin(),
        adventure.getBattle()->getPlayer(0).getHand().end(),
        std::back_inserter(state.hand),
        [](const auto& card) {
            return CardState(card);
        }
    );
    state.drawPileSize = adventure.getBattle()->getPlayer(0).getDrawPileSize();
    state.discardPileSize = adventure.getBattle()->getPlayer(0).getDiscardPileSize();
    state.pendingDiscardCount = adventure.getBattle()->getPlayer(0).getPendingDiscardCount();
    state.result = adventure.getBattle()->getResult();
    for (int i = 0; i < static_cast<int>(state.enemies.size()); ++i) {
        state.enemies[i].targetIndex =
            adventure.getBattle()->getEnemyTargetIndex(i);
    }
    return state;
}

bool LocalBattleViewModel::playCard(int cardIndex, int targetIndex) {
    if (adventure.playCard(cardIndex, targetIndex)) {
        notifyChange();
        return true;
    }
    return false;
}

bool LocalBattleViewModel::discardCard(int cardIndex) {
    if (adventure.discardCard(cardIndex)) {
        notifyChange();
        return true;
    }
    return false;
}

bool LocalBattleViewModel::endTurn() {
    if (adventure.endTurn()) {
        notifyChange();
        return true;
    }
    return false;
}
} // namespace game::client