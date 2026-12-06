// BattleViewModel.h

#ifndef BATTLE_VIEWMODEL_H
#define BATTLE_VIEWMODEL_H

#include "state/BattleState.h"
namespace game::client {
class BattleViewModel {

public:
    BattleViewModel() = default;
    virtual ~BattleViewModel() = default;
    virtual BattleState getBattleState() const  = 0;
    virtual bool playCard(int cardIndex, int targetIndex = -1)  = 0;
    virtual bool discardCard(int cardIndex)  = 0;
    virtual bool endTurn()  = 0;
};
}

#endif