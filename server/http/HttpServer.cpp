// HttpServer.cpp

#include <optional>
#include <string>

#include <httplib.h>
#include <nlohmann/json.hpp>
#include <nlohmann/json_fwd.hpp>

#include "auth/Auth.h"
#include "database/UserRepository.h"
#include "http/HttpServer.h"
#include "room/RoomManager.h"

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
    server.Post("/game/rooms", [this](const auto& req, auto& res) {
        findRoom(req, res);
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

void HTTPServer::findRoom(const httplib::Request& req, httplib::Response& res) {
    res.set_content(roomManager.listRoom().dump(), "application/json");
    res.status = 200;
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
    nlohmann::json response = {
        {"status", 1},
        {"user_id", userID}
    };
    session.sendMessage(userID, response.dump());
    broadcastRoomState(userID);
    while (ws.read(message)) {
        handleCommand(message, userID);
    }
    roomManager.onDisconnect(userID);
    session.removeClient(userID);
    broadcastRoomState(userID);
}

bool HTTPServer::start(const std::string& host, int port) {
    return server.listen(host, port);
}

void HTTPServer::handleCommand(const std::string& command, int userID) {
    try {
        auto message = nlohmann::json::parse(command);
        std::string cmd = message.at("cmd").get<std::string>();
        const auto& data = message.at("data");
        if (cmd == "create_room") {
            nlohmann::json result;
            auto roomID = roomManager.createRoom(
                userID,
                data.at("character").get<int>()
            );
            if (roomID.has_value()) {
                result = {
                    {"status", 1},
                    {"room_id", *roomID}
                };
            }
            else {
                result = {
                    {"status", 0}
                };
            }
            session.sendMessage(userID, result.dump());
        }
        else if (cmd == "join_room") {
            bool success = roomManager.joinRoom(
                data.at("room_id").get<std::string>(),
                userID,
                data.at("character").get<int>()
            );
            if (success) {
                broadcastRoomState(userID);
            }
            else {
                session.sendMessage(userID, R"({"status": 0})");
            }
        }
        else if (cmd == "leave_room") {
            auto result = roomManager.leave(userID);
            if (!result.has_value()) {
                session.sendMessage(userID, R"({"status": 0})");
            }
            else {
                std::string message = result->dump();
                for (int player : result->at("members")) {
                    session.sendMessage(player, message);
                }
            }
        }
        else if (cmd == "play_card") {
            bool success = roomManager.playCard(
                userID,
                data.at("card_index").get<int>(),
                data.contains("target_index") ? data.at("target_index").get<int>() : -1
            );
            if (success) {
                broadcastRoomState(userID);
            }
            else {
                session.sendMessage(userID, R"({"status": 0})");
            }
            session.sendMessage(userID, R"({"type":"battle_ack"})");
        }
        else if (cmd == "discard_card") {
            bool success = roomManager.discardCard(
                userID,
                data.at("card_index").get<int>()
            );
            if (success) {
                broadcastRoomState(userID);
            }
            else {
                session.sendMessage(userID, R"({"status": 0})");
            }
            session.sendMessage(userID, R"({"type":"battle_ack"})");
        }
        else if (cmd == "end_turn") {
            bool success = roomManager.endTurn(userID);
            if (success) {
                broadcastRoomState(userID);
            }
            else {
                session.sendMessage(userID, R"({"status": 0})");
            }
            session.sendMessage(userID, R"({"type":"battle_ack"})");
        }
    }
    catch (const nlohmann::json::exception&) {
        return;
    }
}

void HTTPServer::broadcastRoomState(int userID) {
    auto state = roomManager.getRoomState(userID);
    if (!state) {
        return;
    }
    std::string message = state->dump();
    for (const auto& member : state->at("members")) {
        int id = member.at("user_id").get<int>();
        session.sendMessage(id, message);
    }
}
} // namespace game::server
