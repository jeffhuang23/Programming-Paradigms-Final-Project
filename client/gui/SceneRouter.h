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
    bool browsingRooms = false;
    bool remoteUpdateScheduled = false;
    bool remoteChanged = false;

    template <typename T>
    void showScene();
    void stopRemoteUpdates();

public:
    explicit SceneRouter(GameContext& context);
    ~SceneRouter();

    void run();
    void loginSuccess();
    void logout();
    void showMainMenu();
    void showCharacterSelect();
    void showRoomDiscovery();
    RemoteGameSession* ensureRemoteSession();
    void startLocalGame(int playerID);
    void exitGame();
};

} // namespace game::client

#endif // SCENE_ROUTER_H
