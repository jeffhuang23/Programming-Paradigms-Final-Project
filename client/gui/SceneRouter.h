// SceneRouter.h

#ifndef SCENE_ROUTER_H
#define SCENE_ROUTER_H

#include <string>

#include "viewmodel/GameContext.h"
#include "viewmodel/RoomDiscoveryViewModel.h"

namespace game::client {

class SceneRouter {
private:
    GameContext& context;
    bool isLoggedIn = false;
    bool selectingCharacter = false;
    bool browsingRooms = false;
    bool remoteUpdateScheduled = false;
    RoomDiscoveryViewModel roomDiscoveryVM;

    template<typename T> void showScene();
    void startRemotePolling();
    void stopRemotePolling();
    void bindRemoteSessionCallbacks();

public:
    explicit SceneRouter(GameContext& context);
    ~SceneRouter();

    RoomDiscoveryViewModel& getRoomDiscoveryViewModel();
    void run();
    void loginSuccess();
    void logout();
    void showMainMenu();
    void showCharacterSelect();
    void showRoomDiscovery();
    void createRemoteRoom();
    void joinRemoteRoom(const std::string& roomID);
    void leaveRemoteRoom();
    void startLocalGame(int playerID);
    void exitGame();
};

} // namespace game::client

#endif
