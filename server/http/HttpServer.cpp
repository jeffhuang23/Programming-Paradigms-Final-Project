// HttpServer.cpp

#include "http/HttpServer.h"
#include "auth/Auth.h"
#include "database/UserRepository.h"
#include "room/RoomManager.h"

#include <httplib.h>
#include <nlohmann/json.hpp>
#include <nlohmann/json_fwd.hpp>

#include <optional>
#include <string>

namespace game::server {
HTTPServer::HTTPServer(UserRepository& user, const core::GameDatabase& gameDatabase)
    : userRepository(user),
      roomManager(gameDatabase) {
    server.Post("/game/register", [this](const auto& req, auto& res) {
        registerUser(req, res);
    });
    server.Post("/game/login", [this](const auto& req, auto& res) {
        login(req, res);
    });
    server.Post("/game/logout", [this](const auto& req, auto& res) {
        logout(req, res);
    });
    server.WebSocket("/game/ws", [this](const auto& req, auto& ws) {
        websocket(req, ws);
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
        if (!userRepository.addUser(username, passwordHash, token)) {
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
        auto user = this->userRepository.findByUserName(username);
        if (!user.has_value()) {
            result = {
                {"status", 0},
                {"msg", "该用户名未被注册"}
            };
        }
        else {
            if (auth::verifyPassword(user->passwordHash, password)) {
                std::string token = auth::generateToken();
                this->userRepository.updateToken(user->id, token);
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
        if (userRepository.clearToken(token)) {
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

void HTTPServer::websocket(const httplib::Request& req, httplib::ws::WebSocket& ws) {
    std::string message;
    if (!ws.read(message)) {
        return;
    }
    auto user = userRepository.findByToken(message);
    if (!user.has_value()) {
        return;
    }
    auto userID = user->id;
    if (!session.addClient(userID, &ws)) {
        return;
    }
    roomManager.onReconnect(userID);
    ws.send(R"({"status": 1})");
    while (ws.read(message)) {
        
    }
    roomManager.onDisconnect(userID);
    session.removeClient(userID);
}

bool HTTPServer::start(const std::string& host, int port) {
    return server.listen(host, port);
}
} // namespace game::server