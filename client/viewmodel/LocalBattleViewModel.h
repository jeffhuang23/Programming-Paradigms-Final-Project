// LocalBattleViewModel.h

#ifndef LOCAL_BATTLE_VIEWMODEL_H
#define LOCAL_BATTLE_VIEWMODEL_H

#include "BattleViewModel.h"
#include "adventure/Adventure.h"
#include "state/BattleState.h"
#include "state/CardState.h"
#include "state/EnemyState.h"

#include <algorithm>
#include <iterator>
namespace game::client {
class LocalBattleViewModel: public BattleViewModel {
private:
    core::Adventure& adventure;

public:
    LocalBattleViewModel(core::Adventure& adventure) : adventure(adventure) {
    }

    // 调用者需要保证此时正处在战斗状态
    virtual BattleState getBattleState() const override{
        BattleState state;
        state.round = adventure.getBattle()->getRound();
        for (int i = 0; i < adventure.getBattle()->getPlayerCount(); ++i) {
            state.players.emplace_back(adventure.getBattle()->getPlayer(i));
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
        return state;
    }

    virtual bool playCard(int cardIndex, int targetIndex = -1) override{
        if(adventure.playCard(cardIndex, targetIndex)){
            notifyChange();
            return true;
        }
        return false;
    }

    virtual bool discardCard(int cardIndex) override{
        if(adventure.discardCard(cardIndex)){
            notifyChange();
            return true;
        }
        return false;
    }

    virtual bool endTurn() override{
        if(adventure.endTurn()){
            notifyChange();
            return true;
        }
        return false;
    }
};
} // namespace game::client

#endif