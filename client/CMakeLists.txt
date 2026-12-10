add_executable(game_client)

target_sources(game_client PRIVATE
    gui/main.cpp
    gui/AppDelegate.cpp
    gui/SceneRouter.cpp
    gui/scene/LoginScene.cpp
    gui/scene/MainMenuScene.cpp
    gui/scene/CharacterSelectScene.cpp
    gui/scene/MapScene.cpp
    gui/scene/BattleScene.cpp
    gui/scene/EventScene.cpp
    gui/scene/RewardScene.cpp
    gui/scene/ResultScene.cpp
    gui/component/CardView.cpp
)

target_include_directories(game_client PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
)

target_link_libraries(game_client PRIVATE
    game::core
    cocos2d
)

if(WIN32)
    cocos_copy_target_dll(game_client)
endif()