// ResultScene.h
// gengerated by Python

#ifndef RESULT_SCENE_H
#define RESULT_SCENE_H

#include "BaseScene.h"

namespace game::client {
class ResultScene : public BaseScene {
public:
    CREATE_FUNC(ResultScene);

    bool init() override {
        return BaseScene::init();
    }

    void refresh() override;
};
} // namespace game::client

#endif
