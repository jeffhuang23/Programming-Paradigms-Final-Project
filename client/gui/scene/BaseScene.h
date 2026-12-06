// BaseScene.h
// gengerated by Python

#ifndef BASE_SCENE_H
#define BASE_SCENE_H

#include "2d/CCScene.h"
#include <cocos2d.h>

namespace game::client {
class BaseScene : public cocos2d::Scene {
public:
    virtual void refresh() = 0;
};
} // namespace game::client

#endif