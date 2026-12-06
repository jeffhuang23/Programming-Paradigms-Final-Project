// SceneRouter.h

#ifndef SCENE_ROUTER_H
#define SCENE_ROUTER_H

#include "viewmodel/GameContext.h"

namespace game::client {

class SceneRouter {
private:
    GameContext& context;
    bool isLoggedIn = false;
    bool selectingCharacter = false;
    template<typename T> void showScene();

public:
    SceneRouter(GameContext& context) : context(context) {
    }
    void run();
    void loginSuccess();
    void logout();
    void showMainMenu();
    void showCharacterSelect();
    void startLocalGame(int playerID);
    void exitGame();
};

} // namespace game::client

#endif