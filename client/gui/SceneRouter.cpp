// SceneRouter.cpp

#include "gui/SceneRouter.h"
#include "CCDirector.h"
#include "adventure/Adventure.h"
#include "gui/scene/BattleScene.h"
#include "gui/scene/CharacterSelectScene.h"
#include "gui/scene/EventScene.h"
#include "gui/scene/LoginScene.h"
#include "gui/scene/MainMenuScene.h"
#include "gui/scene/MapScene.h"
#include "gui/scene/ResultScene.h"
#include "gui/scene/RewardScene.h"
namespace game::client {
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

void SceneRouter::run() {
    if (!isLoggedIn) {
        showScene<LoginScene>();
        return;
    }
    if (!context.hasSession()) {
        if (selectingCharacter) {
            showScene<CharacterSelectScene>();
        }
        else {
            showScene<MainMenuScene>();
        }
        return;
    }
    switch (context.getLocalSession().getAdventureViewModel().getState()) {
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
}

void SceneRouter::exitGame(){
    context.exitGame();
    selectingCharacter = false;
    run();
}

void SceneRouter::loginSuccess(){
    isLoggedIn = true;
    run();
}

void SceneRouter::showCharacterSelect(){
    selectingCharacter = true;
    run();
}

void SceneRouter::logout(){
    context.exitGame();
    isLoggedIn = false;
    selectingCharacter = false;
    run();
}

void SceneRouter::startLocalGame(int playerID){
    context.startLocalGame(playerID);
    selectingCharacter = false;
    context.getLocalSession().getAdventureViewModel().setOnChange([this]{run();});
    context.getLocalSession().getBattleViewModel().setOnChange([this]{run();});
    run();
}

void SceneRouter::showMainMenu(){
    selectingCharacter = false;
    run();
}
} // namespace game::client