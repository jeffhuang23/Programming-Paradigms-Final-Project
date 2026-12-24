if(ANDROID)
    add_library(game_client SHARED)
else()
    add_executable(game_client)
endif()

find_package(httplib CONFIG REQUIRED)
find_package(Threads REQUIRED)

target_sources(game_client PRIVATE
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
    gui/scene/RoomDiscoveryScene.h
    gui/scene/RoomDiscoveryScene.cpp
    gui/component/CardView.cpp
    viewmodel/ObservableViewModel.h
    viewmodel/AdventureViewModel.h
    viewmodel/BattleViewModel.h
    viewmodel/LocalBattleViewModel.h
    viewmodel/GameContext.h
    viewmodel/GameSession.h
    viewmodel/LocalGameSession.h
    viewmodel/RoomDiscoveryViewModel.h
    viewmodel/RoomDiscoveryViewModel.cpp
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

if(ANDROID)
    target_sources(game_client PRIVATE
        platform/android/jni/main.cpp
    )
elseif(CMAKE_SYSTEM_NAME STREQUAL "iOS")
    target_sources(game_client PRIVATE
        platform/ios/main.m
        platform/ios/AppController.h
        platform/ios/AppController.mm
        platform/ios/RootViewController.h
        platform/ios/RootViewController.mm
        platform/ios/SceneDelegate.h
        platform/ios/SceneDelegate.mm
    )
else()
    target_sources(game_client PRIVATE
        gui/main.cpp
    )
endif()

target_include_directories(game_client PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
)

if(ANDROID)
    target_link_libraries(game_client PRIVATE
        -Wl,--whole-archive
        cpp_android_spec
        -Wl,--no-whole-archive
    )
endif()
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

if(CMAKE_SYSTEM_NAME STREQUAL "iOS")
    target_link_libraries(game_client PRIVATE
        "-framework CFNetwork"
        "-framework CoreFoundation"
    )

    set_target_properties(game_client PROPERTIES
        MACOSX_BUNDLE TRUE
        OUTPUT_NAME "Slay the Summit"
        XCODE_ATTRIBUTE_SKIP_INSTALL "NO"
        XCODE_ATTRIBUTE_INSTALL_PATH "/Applications"
        MACOSX_BUNDLE_GUI_IDENTIFIER
            "com.chenxuanhuang.slaythesummit"
        MACOSX_BUNDLE_INFO_PLIST
            "${CMAKE_CURRENT_SOURCE_DIR}/platform/ios/Info.plist"

        XCODE_ATTRIBUTE_PRODUCT_BUNDLE_IDENTIFIER
            "com.chenxuanhuang.slaythesummit"
        XCODE_ATTRIBUTE_TARGETED_DEVICE_FAMILY "1,2"
        XCODE_ATTRIBUTE_ENABLE_BITCODE "NO"
        XCODE_ATTRIBUTE_CLANG_ENABLE_OBJC_ARC "YES"
        XCODE_ATTRIBUTE_CODE_SIGN_STYLE "Automatic"
        XCODE_ATTRIBUTE_ASSETCATALOG_COMPILER_APPICON_NAME
            "AppIcon"
        XCODE_ATTRIBUTE_INFOPLIST_FILE
            "${CMAKE_CURRENT_SOURCE_DIR}/platform/ios/Info.plist"
    )

    set(IOS_RESOURCES
        platform/ios/LaunchScreen.storyboard
        platform/ios/LaunchScreenBackground.png
        platform/ios/Images.xcassets
    )

    set_source_files_properties(
        ${IOS_RESOURCES}
        PROPERTIES MACOSX_PACKAGE_LOCATION Resources
    )

    target_sources(game_client PRIVATE ${IOS_RESOURCES})

    file(GLOB_RECURSE GAME_ASSETS CONFIGURE_DEPENDS
        "${PROJECT_SOURCE_DIR}/assets/*"
    )

    foreach(asset IN LISTS GAME_ASSETS)
        file(RELATIVE_PATH relativePath
            "${PROJECT_SOURCE_DIR}" "${asset}"
        )

        get_filename_component(directory
            "${relativePath}" DIRECTORY
        )

        set_source_files_properties("${asset}" PROPERTIES
            MACOSX_PACKAGE_LOCATION "Resources/${directory}"
        )
    endforeach()

    target_sources(game_client PRIVATE ${GAME_ASSETS})

elseif(APPLE)
    set_target_properties(game_client PROPERTIES
        MACOSX_BUNDLE TRUE
        MACOSX_BUNDLE_BUNDLE_NAME "Slay the Summit"
        MACOSX_BUNDLE_GUI_IDENTIFIER "com.chenxuanhuang.slaythesummit"
        OUTPUT_NAME "Slay the Summit"
        MACOSX_BUNDLE_BUNDLE_VERSION "${PROJECT_VERSION}"
        MACOSX_BUNDLE_SHORT_VERSION_STRING "${PROJECT_VERSION}"
        MACOSX_BUNDLE_ICON_FILE "AppIcon.icns"
    )
    set_source_files_properties(
    platform/macos/AppIcon.icns
    PROPERTIES MACOSX_PACKAGE_LOCATION Resources
    )

    target_sources(game_client PRIVATE
        platform/macos/AppIcon.icns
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