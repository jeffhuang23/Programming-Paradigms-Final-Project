set(COCOS2DX_ROOT_PATH
    "${CMAKE_CURRENT_SOURCE_DIR}/cocos2d-x"
)

list(APPEND CMAKE_MODULE_PATH
    "${COCOS2DX_ROOT_PATH}/cmake/Modules"
)

if(CMAKE_VERSION VERSION_GREATER_EQUAL "4.0")
    set(CMAKE_POLICY_VERSION_MINIMUM 3.5)
endif()

include(CocosBuildSet)

set(BUILD_LUA_LIBS OFF)
set(BUILD_EXT_OPENSSL OFF CACHE BOOL "Disable bundled OpenSSL" FORCE)

find_package(OpenSSL REQUIRED)

add_library(ext_ssl INTERFACE)
target_link_libraries(ext_ssl INTERFACE OpenSSL::SSL)

add_library(ext_crypto INTERFACE)
target_link_libraries(ext_crypto INTERFACE OpenSSL::Crypto)

add_subdirectory(
    "${COCOS2DX_ROOT_PATH}/cocos"
    "${CMAKE_CURRENT_BINARY_DIR}/cocos"
    EXCLUDE_FROM_ALL
)

if(ANDROID)
    add_subdirectory(
        "${COCOS2DX_ROOT_PATH}/cocos/platform/android"
        "${CMAKE_CURRENT_BINARY_DIR}/cocos_android"
        EXCLUDE_FROM_ALL
    )
endif()