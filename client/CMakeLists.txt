add_library(game_client STATIC)

target_sources(game_client PRIVATE
    gui/SceneRouter.cpp
)

target_include_directories(game_client PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
)

target_link_libraries(game_client PUBLIC
    game::core
    cocos2d
)

add_library(game::client ALIAS game_client)