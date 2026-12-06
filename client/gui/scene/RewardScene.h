// RewardScene.h
// gengerated by Python

#ifndef REWARD_SCENE_H
#define REWARD_SCENE_H

#include "BaseScene.h"

namespace game::client {
class RewardScene : public BaseScene {
public:
    CREATE_FUNC(RewardScene);

    bool init() override {
        return BaseScene::init();
    }

    void refresh() override;
};
} // namespace game::client

#endif
