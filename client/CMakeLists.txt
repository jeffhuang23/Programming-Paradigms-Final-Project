add_executable(game_client)

find_package(httplib CONFIG REQUIRED)
find_package(Threads REQUIRED)

target_sources(game_client PRIVATE
    gui/main.cpp
    gui/AppDelegate.h
    gui/AppDelegate.cpp
    gui/SceneRouter.h
    gui/SceneRouter.cpp
    gui/component/AdventureUIHelper.h
    gui/scene/BaseScene.h
    gui/scene/LoginScene.h
    gui/scene/LoginScene.cpp
    gui/scene/MainMenuScene.h
    gui/scene/MainMenuScene.cpp
    gui/scene/CharacterSelectScene.h
    gui/scene/CharacterSelectScene.cpp
    gui/scene/MapScene.h
    gui/scene/MapScene.cpp
    gui/scene/BattleScene.h
    gui/scene/BattleScene.cpp
    gui/scene/EventScene.h
    gui/scene/EventScene.cpp
    gui/scene/RewardScene.h
    gui/scene/RewardScene.cpp
    gui/scene/ResultScene.h
    gui/scene/ResultScene.cpp
    gui/component/CardView.cpp
    viewmodel/ObservableViewModel.h
    viewmodel/AdventureViewModel.h
    viewmodel/BattleViewModel.h
    viewmodel/LocalBattleViewModel.h
    viewmodel/GameContext.h
    viewmodel/GameSession.h
    viewmodel/LocalGameSession.h
    viewmodel/state/BattleState.h
    viewmodel/state/CardState.h
    viewmodel/state/CharacterState.h
    viewmodel/state/EnemyState.h
    viewmodel/state/EventState.h
    viewmodel/state/MapNodeState.h
    viewmodel/state/PlayerState.h
    viewmodel/state/RelicState.h
    viewmodel/state/StateParser.h
    viewmodel/state/StateParser.cpp
    viewmodel/RemoteBattleViewModel.h
    viewmodel/RemoteBattleViewModel.cpp
    network/NetworkClient.h
    viewmodel/RemoteGameSession.h
    viewmodel/RemoteGameSession.cpp
    network/NetworkClient.cpp
    viewmodel/LocalBattleViewModel.cpp
)

target_include_directories(game_client PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
)

target_link_libraries(game_client PRIVATE
    game::core
    cocos2d
    nlohmann_json::nlohmann_json
    httplib::httplib
    Threads::Threads
)

if(WIN32)
    cocos_copy_target_dll(game_client)
endif()

if(APPLE)
    set_target_properties(game_client PROPERTIES
        MACOSX_BUNDLE TRUE
        MACOSX_BUNDLE_BUNDLE_NAME "Slay the Summit"
        MACOSX_BUNDLE_GUI_IDENTIFIER "com.chenxuanhuang.slaythesummit"
        OUTPUT_NAME "Slay the Summit"
        MACOSX_BUNDLE_BUNDLE_VERSION "${PROJECT_VERSION}"
        MACOSX_BUNDLE_SHORT_VERSION_STRING "${PROJECT_VERSION}"
    )

    add_custom_target(copy_game_assets
        COMMAND ${CMAKE_COMMAND} -E rm -rf
            "$<TARGET_BUNDLE_CONTENT_DIR:game_client>/Resources/assets"
        COMMAND ${CMAKE_COMMAND} -E copy_directory
            "${PROJECT_SOURCE_DIR}/assets"
            "$<TARGET_BUNDLE_CONTENT_DIR:game_client>/Resources/assets"
        DEPENDS game_client
        COMMENT "Copying game assets into macOS bundle"
        VERBATIM
    )
endif()