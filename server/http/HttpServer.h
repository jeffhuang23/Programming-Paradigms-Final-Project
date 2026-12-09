// HttpServer.h

#ifndef HTTP_SERVER_H
#define HTTP_SERVER_H

#include <httplib.h>
#include <string>

#include "data/GameDatabase.h"
#include "database/UserRepository.h"
#include "http/SessionManager.h"
#include "room/RoomManager.h"
namespace game::server {
class HTTPServer {
private:
    UserRepository& userRepository;
    SessionManager session;
    RoomManager roomManager;
    httplib::Server server;

    void registerUser(const httplib::Request& req, httplib::Response& res);
    void login(const httplib::Request& req, httplib::Response& res);
    void logout(const httplib::Request& req, httplib::Response& res);
    void websocket(const httplib::Request& req, httplib::ws::WebSocket& ws);

public:
    HTTPServer(UserRepository& user, const core::GameDatabase& gameDatabase);
    bool start(const std::string& host, int port);
};
} // namespace game::server

#endif