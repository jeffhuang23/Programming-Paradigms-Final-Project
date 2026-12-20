// SceneRouter.cpp
// startRemotePolling()、stopRemotePolling() 及 exitingRemoteRoom 退房等待与超时逻辑由 Antigravity (Gemini) 辅助生成，经人工审核与联机实测无误后使用（详见 docs/ai-records/009-dev-chat-transcript.md）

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
    if (director == nullptr ||
        director->getScheduler() == nullptr) {
        return;
    }
    remoteUpdateScheduled = true;
    director->getScheduler()->schedule(
        [this](float dt) {
            if (!context.hasSession() ||
                dynamic_cast<RemoteGameSession*>(
                    &context.getSession()
                ) == nullptr) {
                exitingRemoteRoom = false;
                stopRemotePolling();
                return;
            }
            bool changed = roomDiscoveryVM.pollRemote(dt);
            if (exitingRemoteRoom) {
                auto* remote = roomDiscoveryVM.getRemoteSessionPtr();
                if (!remote || !remote->isConnected()) {
                    exitingRemoteRoom = false;
                    exitRoomMessage = "连接已断开，未能确认退出房间";
                    stopRemotePolling();
                    roomDiscoveryVM.resetPending();
                    context.exitGame();
                    selectingCharacter = false;
                    browsingRooms = true;
                    roomDiscoveryVM.setStatusMessage(exitRoomMessage);
                    return;
                }
                if (remote->isAuthenticated() &&
                    remote->getRoomID().empty() &&
                    remote->getRoomStatus() == RoomStatus::NONE) {
                    exitingRemoteRoom = false;
                    exitGame();
                    return;
                }
                exitRoomElapsed += dt;
                if (remote->getRejectionCount() != exitRoomRejectionCount ||
                    exitRoomElapsed >= 5.0f) {
                    exitingRemoteRoom = false;
                    exitRoomMessage = "退出房间失败，请重试";
                    roomDiscoveryVM.setStatusMessage(exitRoomMessage);
                    return;
                }
                return;
            }
            if (changed) {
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
    if (exitingRemoteRoom) {
        return;
    }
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
        if (roomDiscoveryVM.shouldStayInLobbyForReconnect()) {
            showScene<RoomDiscoveryScene>();
            return;
        }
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
    if (exitingRemoteRoom) {
        return;
    }
    if (context.hasSession()) {
        auto* remote = dynamic_cast<RemoteGameSession*>(&context.getSession());
        if (remote && !remote->getRoomID().empty()) {
            roomDiscoveryVM.resetPending();
            exitRoomRejectionCount = remote->getRejectionCount();
            if (!remote->leaveRoom()) {
                exitRoomMessage = "发送退出房间请求失败，请重试";
                roomDiscoveryVM.setStatusMessage(exitRoomMessage);
                return;
            }
            exitingRemoteRoom = true;
            exitRoomElapsed = 0.0f;
            exitRoomMessage = "正在退出房间...";
            roomDiscoveryVM.setStatusMessage(exitRoomMessage);
            auto* current =
                cocos2d::Director::getInstance()->getRunningScene();
            if (auto* currentScene =
                dynamic_cast<BaseScene*>(current)) {
                currentScene->refresh();
            }
            startRemotePolling();
            return;
        }
    }
    stopRemotePolling();
    roomDiscoveryVM.resetPending();
    context.exitGame();
    exitRoomMessage.clear();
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
    if (context.isLoggedIn() && roomDiscoveryVM.beginAutoReconnectCheck()) {
        bindRemoteSessionCallbacks();
    }
    run();
}

void SceneRouter::createRemoteRoom() {
    if (exitingRemoteRoom) {
        return;
    }
    exitRoomMessage.clear();
    if (roomDiscoveryVM.createRoom()) {
        bindRemoteSessionCallbacks();
    }
}

void SceneRouter::joinRemoteRoom(const std::string& roomID) {
    if (exitingRemoteRoom) {
        return;
    }
    exitRoomMessage.clear();
    if (roomDiscoveryVM.joinRoom(roomID)) {
        bindRemoteSessionCallbacks();
    }
}

void SceneRouter::acceptReconnect() {
    if (exitingRemoteRoom) {
        return;
    }
    exitRoomMessage.clear();
    roomDiscoveryVM.acceptReconnectPrompt();
    run();
}

void SceneRouter::declineReconnect() {
    if (exitingRemoteRoom) {
        return;
    }
    exitRoomMessage.clear();
    roomDiscoveryVM.declineReconnectPrompt();
}

void SceneRouter::leaveRemoteRoom() {
    if (exitingRemoteRoom) {
        return;
    }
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
    exitGame();
}

} // namespace game::client
