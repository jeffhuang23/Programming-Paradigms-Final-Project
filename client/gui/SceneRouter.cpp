// SceneRouter.cpp

#include "gui/SceneRouter.h"
#include "CCDirector.h"
#include "CCScheduler.h"
#include "adventure/Adventure.h"
#include "gui/scene/BattleScene.h"
#include "gui/scene/CharacterSelectScene.h"
#include "gui/scene/EventScene.h"
#include "gui/scene/LoginScene.h"
#include "gui/scene/MainMenuScene.h"
#include "gui/scene/MapScene.h"
#include "gui/scene/ResultScene.h"
#include "gui/scene/RewardScene.h"
#include "gui/scene/RoomDiscoveryScene.h"
#include "viewmodel/LocalGameSession.h"
#include "viewmodel/RemoteGameSession.h"

namespace game::client {

SceneRouter::SceneRouter(GameContext& context)
    : context(context)
    , roomDiscoveryVM(context) {
    roomDiscoveryVM.setOnChange([this]() { run(); });
}

SceneRouter::~SceneRouter() {
    stopRemotePolling();
}

RoomDiscoveryViewModel& SceneRouter::getRoomDiscoveryViewModel() {
    return roomDiscoveryVM;
}

template <typename T>
void SceneRouter::showScene() {
    auto* director = cocos2d::Director::getInstance();
    auto* current = director->getRunningScene();
    if (auto* currentScene = dynamic_cast<T*>(current)) {
        currentScene->refresh();
        return;
    }
    auto* scene = T::create();
    scene->bind(context, *this);
    scene->refresh();
    if (current) {
        director->replaceScene(scene);
    }
    else {
        director->runWithScene(scene);
    }
}

void SceneRouter::startRemotePolling() {
    if (remoteUpdateScheduled) {
        return;
    }
    auto* director = cocos2d::Director::getInstance();
    if (director == nullptr || director->getScheduler() == nullptr) {
        return;
    }
    remoteUpdateScheduled = true;
    director->getScheduler()->schedule(
        [this](float) {
            if (!context.hasSession() ||
                dynamic_cast<RemoteGameSession*>(&context.getSession()) == nullptr) {
                stopRemotePolling();
                return;
            }
            if (roomDiscoveryVM.pollRemote()) {
                run();
            }
        },
        this,
        0.05f,
        false,
        "scene_router_remote_poll"
    );
}

void SceneRouter::stopRemotePolling() {
    if (!remoteUpdateScheduled) {
        return;
    }
    if (auto* director = cocos2d::Director::getInstance()) {
        if (auto* scheduler = director->getScheduler()) {
            scheduler->unschedule("scene_router_remote_poll", this);
        }
    }
    remoteUpdateScheduled = false;
}

void SceneRouter::bindRemoteSessionCallbacks() {
    if (!context.hasSession()) {
        return;
    }
    if (auto* remote = dynamic_cast<RemoteGameSession*>(&context.getSession())) {
        remote->getBattleViewModel().setOnChange([this]() { run(); });
        startRemotePolling();
    }
}

void SceneRouter::run() {
    if (!isLoggedIn) {
        showScene<LoginScene>();
        return;
    }
    if (!context.hasSession()) {
        if (selectingCharacter) {
            showScene<CharacterSelectScene>();
        }
        else if (browsingRooms) {
            showScene<RoomDiscoveryScene>();
        }
        else {
            showScene<MainMenuScene>();
        }
        return;
    }

    if (auto* local = dynamic_cast<LocalGameSession*>(&context.getSession())) {
        switch (local->getAdventureViewModel().getState()) {
        case game::core::AdventureState::BATTLE:
            showScene<BattleScene>();
            break;
        case game::core::AdventureState::EVENT:
            showScene<EventScene>();
            break;
        case game::core::AdventureState::MAP:
            showScene<MapScene>();
            break;
        case game::core::AdventureState::REWARD:
            showScene<RewardScene>();
            break;
        case game::core::AdventureState::WIN:
        case game::core::AdventureState::LOSE:
            showScene<ResultScene>();
            break;
        }
        return;
    }

    if (auto* remote = dynamic_cast<RemoteGameSession*>(&context.getSession())) {
        switch (remote->getRoomStatus()) {
        case RoomStatus::PLAYING:
        case RoomStatus::PAUSED:
            showScene<BattleScene>();
            break;
        case RoomStatus::FINISHED:
            showScene<ResultScene>();
            break;
        case RoomStatus::WAITING:
        case RoomStatus::NONE:
            if (browsingRooms) {
                showScene<RoomDiscoveryScene>();
            }
            else {
                showScene<MainMenuScene>();
            }
            break;
        }
    }
}

void SceneRouter::exitGame() {
    stopRemotePolling();
    roomDiscoveryVM.resetPending();
    context.exitGame();
    selectingCharacter = false;
    browsingRooms = false;
    run();
}

void SceneRouter::loginSuccess() {
    isLoggedIn = true;
    run();
}

void SceneRouter::showCharacterSelect() {
    selectingCharacter = true;
    browsingRooms = false;
    run();
}

void SceneRouter::showRoomDiscovery() {
    browsingRooms = true;
    selectingCharacter = false;
    roomDiscoveryVM.refreshRooms();
    run();
}

void SceneRouter::createRemoteRoom() {
    if (roomDiscoveryVM.createRoom()) {
        bindRemoteSessionCallbacks();
    }
}

void SceneRouter::joinRemoteRoom(const std::string& roomID) {
    if (roomDiscoveryVM.joinRoom(roomID)) {
        bindRemoteSessionCallbacks();
    }
}

void SceneRouter::leaveRemoteRoom() {
    roomDiscoveryVM.leaveRoom();
}

void SceneRouter::logout() {
    stopRemotePolling();
    roomDiscoveryVM.resetPending();
    if (context.isLoggedIn()) {
        context.logout();
    }
    context.exitGame();
    isLoggedIn = false;
    selectingCharacter = false;
    browsingRooms = false;
    run();
}

void SceneRouter::startLocalGame(int playerID) {
    stopRemotePolling();
    context.startLocalGame(playerID);
    selectingCharacter = false;
    browsingRooms = false;
    context.getLocalSession().getAdventureViewModel().setOnChange([this]() { run(); });
    context.getLocalSession().getBattleViewModel().setOnChange([this]() { run(); });
    run();
}

void SceneRouter::showMainMenu() {
    if (context.hasSession() &&
        dynamic_cast<RemoteGameSession*>(&context.getSession()) != nullptr) {
        roomDiscoveryVM.leaveRoom();
        stopRemotePolling();
        roomDiscoveryVM.resetPending();
        context.exitGame();
    }
    selectingCharacter = false;
    browsingRooms = false;
    run();
}

} // namespace game::client
