// RemoteBattleViewModel.h
// Codex 调整 updateState() 和 clearPending() 的返回值，供会话合并通知（AI-010）。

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
    bool pending = false;

public:
    RemoteBattleViewModel(NetworkClient& netWorkClient);
    virtual BattleState getBattleState() const override;
    virtual bool playCard(int cardIndex, int targetIndex = -1) override;
    virtual bool discardCard(int cardIndex) override;
    virtual bool endTurn() override;
    bool updateState(BattleState newState);
    bool isPending() const override;
    bool clearPending();
};
} // namespace game::client

#endif