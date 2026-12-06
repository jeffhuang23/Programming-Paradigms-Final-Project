add_library(game_client INTERFACE)

target_include_directories(game_client INTERFACE
    ${CMAKE_CURRENT_SOURCE_DIR}
)

target_link_libraries(game_client INTERFACE
    game::core
)

add_library(game::client ALIAS game_client)