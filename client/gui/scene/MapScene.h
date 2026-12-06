// MapScene.h
// gengerated by Python

#ifndef MAP_SCENE_H
#define MAP_SCENE_H

#include "BaseScene.h"

namespace game::client {
class MapScene : public BaseScene {
public:
    CREATE_FUNC(MapScene);

    bool init() override {
        return BaseScene::init();
    }

    void refresh() override;
};
} // namespace game::client

#endif
