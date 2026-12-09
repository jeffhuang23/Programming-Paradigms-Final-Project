add_executable(game_server)

find_package(httplib CONFIG REQUIRED)
find_package(OpenSSL REQUIRED)

target_sources(game_server PRIVATE
    database/Database.cpp
    database/User.h
    database/Database.h
    database/UserRepository.h
    database/UserRepository.cpp
    auth/Auth.h
    auth/Auth.cpp
    main.cpp
    http/HttpServer.h
    http/HttpServer.cpp
    room/RoomManager.h
    room/Room.h
    http/SessionManager.h
    http/SessionManager.cpp
    room/Room.cpp
    room/RoomManager.cpp
)

target_include_directories(game_server PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
)

target_link_libraries(game_server PRIVATE
    game::core
    asio::asio
    SQLiteCpp
    nlohmann_json::nlohmann_json
    spdlog::spdlog
    httplib::httplib
    OpenSSL::SSL
    OpenSSL::Crypto
)