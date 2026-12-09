// HttpServer.h

#ifndef HTTP_SERVER_H
#define HTTP_SERVER_H

#include <httplib.h>
#include <string>

#include "database/UserRepository.h"
#include "http/SessionManager.h"
namespace game::server {
class HTTPServer{
private:
    UserRepository& userRepository;
    httplib::Server server;
    SessionManager session;
    void registerUser(const httplib::Request& req, httplib::Response& res);
    void login(const httplib::Request& req, httplib::Response& res);
    void logout(const httplib::Request& req, httplib::Response& res);
    void websocket(const httplib::Request& req, httplib::ws::WebSocket& ws);

public:
    HTTPServer(UserRepository& user);
    bool start(const std::string& host, int port);
};
}

#endif