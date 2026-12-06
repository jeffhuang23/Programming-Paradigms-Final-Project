// BattleScene.h
// gengerated by Python

#ifndef BATTLE_SCENE_H
#define BATTLE_SCENE_H

#include "BaseScene.h"

namespace game::client {
class BattleScene : public BaseScene {
public:
    CREATE_FUNC(BattleScene);

    bool init() override {
        return BaseScene::init();
    }

    void refresh() override;
};
} // namespace game::client

#endif
