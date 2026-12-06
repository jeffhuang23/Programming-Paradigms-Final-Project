// MainMenuScene.h
// gengerated by Python

#ifndef MAIN_MENU_SCENE_H
#define MAIN_MENU_SCENE_H

#include "BaseScene.h"

namespace game::client {
class MainMenuScene : public BaseScene {
public:
    CREATE_FUNC(MainMenuScene);

    bool init() override {
        return BaseScene::init();
    }

    void refresh() override;
};
} // namespace game::client

#endif
