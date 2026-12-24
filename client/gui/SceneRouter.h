// SceneRouter.h
// Codex 按开发者确认的方案精简房间接口，保留调度和导航（AI-010）。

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

    template<typename T> void showScene();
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

#endif
