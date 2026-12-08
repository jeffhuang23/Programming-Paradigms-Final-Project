// HttpServer.cpp

#include "http/HttpServer.h"
#include "auth/Auth.h"
#include "database/UserRepository.h"

#include <httplib.h>
#include <nlohmann/json.hpp>
#include <nlohmann/json_fwd.hpp>

#include <optional>
#include <string>

namespace game::server {
HTTPServer::HTTPServer(UserRepository& user) : user(user) {
    server.Post("/game/register", [this](const auto& req, auto& res) {
        registerUser(req, res);
    });
    server.Post("/game/login", [this](const auto& req, auto& res){
        login(req, res);
    });
    server.Post("/game/logout", [this](const auto& req, auto& res){
        logout(req, res);
    });
}

void HTTPServer::registerUser(const httplib::Request& req, httplib::Response& res) {
    nlohmann::json result;
    try {
        auto data = nlohmann::json::parse(req.body);
        std::string username = data.at("username").get<std::string>();
        std::string password = data.at("password").get<std::string>();
        std::string passwordHash = auth::hashPassword(password);
        std::string token = auth::generateToken();
        if (!user.addUser(username, passwordHash, token)) {
            result = {
                {"status", 0},
                {"msg", "用户名已被占用"}
            };
        }
        else {
            result = {
                {"status", 1},
                {"token", token}
            };
        }
        res.status = 200;
    }
    catch (const nlohmann::json::exception&) {
        res.status = 400;
        result = {
            {"status", 0},
            {"msg", "用户传入参数错误"}
        };
    }
    res.set_content(result.dump(), "application/json");
}

void HTTPServer::login(const httplib::Request& req, httplib::Response& res) {
    nlohmann::json result;
    try {
        auto data = nlohmann::json::parse(req.body);
        std::string username = data.at("username").get<std::string>();
        std::string password = data.at("password").get<std::string>();
        auto user = this->user.findByUserName(username);
        if (!user.has_value()) {
            result = {
                {"status", 0},
                {"msg", "该用户名未被注册"}
            };
        }
        else {
            if (auth::verifyPassword(user->passwordHash, password)) {
                std::string token = auth::generateToken();
                this->user.updateToken(user->id, token);
                result = {
                    {"status", 1},
                    {"token", token}
                };
            }
            else {
                result = {
                    {"status", 0},
                    {"msg", "密码错误"}
                };
            }
        }
        res.status = 200;
    }
    catch (const nlohmann::json::exception&) {
        res.status = 400;
        result = {
            {"status", 0},
            {"msg", "用户传入参数错误"}
        };
    }
    res.set_content(result.dump(), "application/json");
}

void HTTPServer::logout(const httplib::Request& req, httplib::Response& res) {
    nlohmann::json result;
    try {
        auto data = nlohmann::json::parse(req.body);
        std::string token = data.at("token").get<std::string>();
        if (user.clearToken(token)) {
            result = {
                {"status", 1}
            };
        }
        else {
            result = {
                {"status", 0},
                {"msg", "未找到token"}
            };
        }
        res.status = 200;
    }
    catch (const nlohmann::json::exception&) {
        res.status = 400;
        result = {
            {"status", 0},
            {"msg", "用户传入参数错误"}
        };
    }
    res.set_content(result.dump(), "application/json");
}

bool HTTPServer::start(const std::string& host, int port){
    return server.listen(host, port);
}
} // namespace game::server