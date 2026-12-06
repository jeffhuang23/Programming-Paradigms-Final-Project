// LoginScene.h
// gengerated by Python

#ifndef LOGIN_SCENE_H
#define LOGIN_SCENE_H

#include "BaseScene.h"

namespace game::client {
class LoginScene : public BaseScene {
public:
    CREATE_FUNC(LoginScene);

    bool init() override {
        return BaseScene::init();
    }

    void refresh() override;
};
} // namespace game::client

#endif
