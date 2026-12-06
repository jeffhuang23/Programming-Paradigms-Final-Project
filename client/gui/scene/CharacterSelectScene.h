// CharacterSelectScene.h
// gengerated by Python

#ifndef CHARACTER_SELECT_SCENE_H
#define CHARACTER_SELECT_SCENE_H

#include "BaseScene.h"

namespace game::client {
class CharacterSelectScene : public BaseScene {
public:
    CREATE_FUNC(CharacterSelectScene);

    bool init() override {
        return BaseScene::init();
    }

    void refresh() override;
};
} // namespace game::client

#endif
