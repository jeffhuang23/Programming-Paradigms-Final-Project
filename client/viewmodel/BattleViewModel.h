// BattleViewModel.h
// 开发者已调整基类，Codex 同步更新 ObservableObject 头文件引用（AI-010）。

#ifndef BATTLE_VIEWMODEL_H
#define BATTLE_VIEWMODEL_H

#include "ObservableObject.h"
#include "state/BattleState.h"
namespace game::client {
class BattleViewModel: public ObservableObject {

public:
    BattleViewModel() = default;
    virtual ~BattleViewModel() = default;
    virtual BattleState getBattleState() const  = 0;
    virtual bool playCard(int cardIndex, int targetIndex = -1)  = 0;
    virtual bool discardCard(int cardIndex)  = 0;
    virtual bool endTurn()  = 0;
    virtual bool isPending() const {
        return false;
    }
};
}

#endif
