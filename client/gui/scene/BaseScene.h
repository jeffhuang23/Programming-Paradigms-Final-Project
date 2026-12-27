// BaseScene.h

// gengerated by Python

#ifndef BASE_SCENE_H
#define BASE_SCENE_H

#include <2d/CCScene.h>
#include <cocos2d.h>

#include "gui/SceneRouter.h"
#include "viewmodel/GameContext.h"

namespace game::client {
class BaseScene : public cocos2d::Scene {
protected:
    GameContext* context = nullptr;
    SceneRouter* scene = nullptr;

public:
    virtual void refresh() = 0;

    void bind(GameContext& context, SceneRouter& router) {
        this->context = &context;
        this->scene = &router;
    }
};
} // namespace game::client

#endif // BASE_SCENE_H
