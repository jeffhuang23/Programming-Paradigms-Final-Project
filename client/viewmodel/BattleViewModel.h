// BattleViewModel.h

#ifndef BATTLE_VIEW_MODEL_H
#define BATTLE_VIEW_MODEL_H

#include "ObservableObject.h"
#include "state/BattleState.h"

namespace game::client {
class BattleViewModel : public ObservableObject {

public:
    BattleViewModel() = default;
    virtual ~BattleViewModel() = default;
    virtual BattleState getBattleState() const = 0;
    virtual bool playCard(int cardIndex, int targetIndex = -1) = 0;
    virtual bool discardCard(int cardIndex) = 0;
    virtual bool endTurn() = 0;

    virtual bool isPending() const {
        return false;
    }
};
}

#endif // BATTLE_VIEW_MODEL_H
