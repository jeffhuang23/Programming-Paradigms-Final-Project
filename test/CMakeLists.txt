add_executable(game_test)

target_sources(game_test PRIVATE
    ReplayTest.cpp
)

target_link_libraries(game_test PRIVATE
    game::core
    GTest::gtest_main
)

include(GoogleTest)

gtest_discover_tests(game_test
    WORKING_DIRECTORY ${PROJECT_SOURCE_DIR}
)