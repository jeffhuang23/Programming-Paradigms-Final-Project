add_executable(game_cli)

target_sources(game_cli PRIVATE main.cpp)

target_link_libraries(game_cli PRIVATE game::core)