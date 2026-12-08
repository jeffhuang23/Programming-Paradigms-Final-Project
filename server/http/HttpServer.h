// HttpServer.h

#ifndef HTTP_SERVER_H
#define HTTP_SERVER_H

#include <httplib.h>
#include <string>

#include "database/UserRepository.h"
namespace game::server {
class HTTPServer{
private:
    UserRepository& user;
    httplib::Server server;
    void registerUser(const httplib::Request& req, httplib::Response& res);
    void login(const httplib::Request& req, httplib::Response& res);
    void logout(const httplib::Request& req, httplib::Response& res);

public:
    HTTPServer(UserRepository& user);
    bool start(const std::string& host, int port);
};
}

#endif