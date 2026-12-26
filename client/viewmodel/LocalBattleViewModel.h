// LocalBattleViewModel.h

#ifndef LOCAL_BATTLE_VIEW_MODEL_H
#define LOCAL_BATTLE_VIEW_MODEL_H

#include "adventure/Adventure.h"
#include "BattleViewModel.h"
#include "state/BattleState.h"

namespace game::client {
class LocalBattleViewModel : public BattleViewModel {
private:
    core::Adventure& adventure;

public:
    LocalBattleViewModel(core::Adventure& adventure);
    virtual BattleState getBattleState() const override;
    virtual bool playCard(int cardIndex, int targetIndex = -1) override;
    virtual bool discardCard(int cardIndex) override;
    virtual bool endTurn() override;
};
} // namespace game::client

#endif // LOCAL_BATTLE_VIEW_MODEL_H
