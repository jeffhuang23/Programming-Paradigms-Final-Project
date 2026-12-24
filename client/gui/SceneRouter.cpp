// SceneRouter.cpp
// 原主线程轮询和退房等待由 Antigravity (Gemini) 辅助生成，经人工审核与联机实测（AI-009）。
// Codex 将退房状态迁入会话，路由在 update() 返回后处理刷新（详见 docs/ai-records/010-remote-session-refactoring.md）。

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
    : context(context) {
}

SceneRouter::~SceneRouter() {
    stopRemoteUpdates();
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
    scene->retain();
    scene->bind(context, *this);
    scene->refresh();
    if (current) {
        director->replaceScene(scene);
    }
    else {
        director->runWithScene(scene);
    }
    scene->release();
}

RemoteGameSession* SceneRouter::ensureRemoteSession() {
    auto* remote = context.startRemoteGame();
    if (!remote || remoteUpdateScheduled) {
        return remote;
    }
    // 回调只标记变化。update 返回后才允许切换场景或销毁会话。
    remote->setOnChange([this]() { remoteChanged = true; });
    remoteUpdateScheduled = true;
    cocos2d::Director::getInstance()->getScheduler()->schedule(
        [this](float dt) {
            context.update(dt);
            if (remoteChanged) {
                remoteChanged = false;
                run();
            }
        },
        this,
        0.05f,
        false,
        "scene_router_remote_update"
    );
    return remote;
}

void SceneRouter::stopRemoteUpdates() {
    if (!remoteUpdateScheduled) {
        return;
    }
    if (auto* remote = context.getRemoteSession()) {
        remote->setOnChange({});
    }
    if (auto* director = cocos2d::Director::getInstance()) {
        if (auto* scheduler = director->getScheduler()) {
            scheduler->unschedule("scene_router_remote_update", this);
        }
    }
    remoteUpdateScheduled = false;
    remoteChanged = false;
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

    auto* remote = context.getRemoteSession();
    const auto operation = remote->getRoomOperation();
    if (operation == RoomOperation::EXITED) {
        exitGame();
        return;
    }
    if (!remote->isConnected()) {
        stopRemoteUpdates();
    }
    if (operation == RoomOperation::AWAITING_RECONNECT ||
        operation == RoomOperation::DECLINING_RECONNECT ||
        operation == RoomOperation::LEAVING) {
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
        showScene<RoomDiscoveryScene>();
        break;
    }
}

void SceneRouter::exitGame() {
    auto* remote = context.getRemoteSession();
    if (remote && !remote->getRoomID().empty()) {
        remote->exitGame();
        return;
    }
    stopRemoteUpdates();
    context.exitGame();
    selectingCharacter = false;
    browsingRooms = false;
    showScene<MainMenuScene>();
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
    if (context.isLoggedIn()) {
        ensureRemoteSession();
    }
    run();
}

void SceneRouter::logout() {
    stopRemoteUpdates();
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
    stopRemoteUpdates();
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
