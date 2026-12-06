// EventScene.h
// gengerated by Python

#ifndef EVENT_SCENE_H
#define EVENT_SCENE_H

#include "BaseScene.h"

namespace game::client {
class EventScene : public BaseScene {
public:
    CREATE_FUNC(EventScene);

    bool init() override {
        return BaseScene::init();
    }

    void refresh() override;
};
} // namespace game::client

#endif
