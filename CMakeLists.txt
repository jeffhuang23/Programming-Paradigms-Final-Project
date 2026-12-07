cmake_minimum_required(VERSION 3.20)
project(
    GameProject
    VERSION 0.1.0
    LANGUAGES C CXX
)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(MSVC)
    add_compile_options(/utf-8)
endif()

option(BUILD_CLIENT "Build game client" ON)
option(BUILD_SERVER "Build game server" ON)
option(BUILD_TESTS "Build unit tests" ON)
option(BUILD_CLI "Build cli tools" ON)

if(BUILD_CLIENT AND WIN32 AND NOT CMAKE_SIZEOF_VOID_P EQUAL 4)
    message(FATAL_ERROR
        "Cocos2d-x 4.0 requires x86 on Windows "
        "with the bundled prebuilt libraries. "
        "Please use an x86-targeting MSVC toolchain."
    )
endif()

find_package(asio CONFIG REQUIRED)
find_package(nlohmann_json CONFIG REQUIRED)
find_package(spdlog CONFIG REQUIRED)
find_package(SQLiteCpp CONFIG REQUIRED)
find_package(GTest CONFIG REQUIRED)

if(BUILD_CLIENT)
    if(APPLE)
        enable_language(OBJC OBJCXX)
    endif()
    add_subdirectory(third_party)
    add_subdirectory(client)
endif()
add_subdirectory(core)

if(BUILD_CLI)
    add_subdirectory(cli)
endif()

if(BUILD_TESTS)
    enable_testing()
    add_subdirectory(test)
endif()

if(BUILD_SERVER)
    add_subdirectory(server)
endif()

# if(BUILD_TESTS)
#     enable_testing()
#     add_subdirectory(tests)
# endif()