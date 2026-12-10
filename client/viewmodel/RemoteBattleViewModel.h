// RemoteBattleViewModel.h

#ifndef REMOTE_BATTLE_VIEWMODEL_H
#define REMOTE_BATTLE_VIEWMODEL_H

#include "network/NetworkClient.h"
#include "viewmodel/BattleViewModel.h"
#include "viewmodel/state/BattleState.h"
namespace game::client {
class RemoteBattleViewModel : public BattleViewModel {
private:
    NetworkClient& networkClient;
    BattleState state;

public:
    RemoteBattleViewModel(NetworkClient& netWorkClient);
    virtual BattleState getBattleState() const override;
    virtual bool playCard(int cardIndex, int targetIndex = -1) override;
    virtual bool discardCard(int cardIndex) override;
    virtual bool endTurn() override;
    void updateState(BattleState newState);
};
} // namespace game::client

#endif