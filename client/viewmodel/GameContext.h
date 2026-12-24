// GameContext.h
// https://chatgpt.com/s/t_6b1a742525508191b10dcb9756a93ddd
// 登录登出为 ChatGPT 直接生成，经人工校验后直接使用
// Codex 调整远端会话的创建、复用与更新入口，保留原有 HTTP 接口（AI-010）。

#ifndef GAME_CONTEXT_H
#define GAME_CONTEXT_H

#include "GameSession.h"
#include "LocalGameSession.h"
#include "data/GameDatabase.h"
#include "network/NetworkClient.h"
#include "RemoteGameSession.h"

#include <nlohmann/json.hpp>

#include <memory>
#include <nlohmann/json_fwd.hpp>
#include <string>
#include <utility>
#include <vector>

namespace game::client {
class GameContext {
private:
    core::GameDatabase database;
    std::unique_ptr<game::client::GameSession> session;
    NetworkClient networkClient;
    std::string token;
    const std::string httpURL = "https://game.shicirecite.cn";
    const std::string wsURL = "wss://game.shicirecite.cn/game/ws";
    std::string errorMessage;
    
public:
    GameContext() = default;
    GameContext(const GameContext&) = delete;
    GameContext& operator=(const GameContext&) = delete;
    void startLocalGame(int playerID) {
        session = std::make_unique<LocalGameSession>(database, playerID);
    }

    void exitGame() {
        session.reset();
    }

    bool hasSession() const {
        return session != nullptr;
    }

    GameSession& getSession() {
        return *session;
    }

    const core::GameDatabase& getDatabase() const {
        return database;
    }

    const std::string& getErrorMessage() const {
        return errorMessage;
    }

    LocalGameSession& getLocalSession() {
        return dynamic_cast<LocalGameSession&>(*session);
    }

    bool login(const std::string& username, const std::string& password) {
        errorMessage.clear();
        auto result = networkClient.post(
            httpURL,
            "/game/login",
            {{"username", username}, {"password", password}}
        );
        if (!result.has_value()) {
            errorMessage = "无法连接服务器";
            return false;
        }
        if (result->at("status").get<int>() == 1) {
            token = result->at("token").get<std::string>();
            return true;
        }
        errorMessage = result->value("msg", "登录失败");
        return false;
    }

    bool registerUser(const std::string& username, const std::string& password) {
        errorMessage.clear();
        auto result = networkClient.post(
            httpURL,
            "/game/register",
            {{"username", username}, {"password", password}}
        );
        if (!result.has_value()) {
            errorMessage = "无法连接服务器";
            return false;
        }
        if (result->at("status").get<int>() == 1) {
            token = result->at("token").get<std::string>();
            return true;
        }
        errorMessage = result->value("msg", "注册失败");
        return false;
    }

    bool logout() {
        errorMessage.clear();
        if (token.empty()) {
            return false;
        }
        auto result = networkClient.post(
            httpURL,
            "/game/logout",
            {{"token", token}}
        );
        if (!result.has_value()) {
            errorMessage = "无法连接服务器";
            return false;
        }
        if (result->at("status").get<int>() == 1) {
            exitGame();
            token.clear();
            return true;
        }
        errorMessage = result->value("msg", "登出失败");
        return false;
    }

    std::vector<std::string> getRooms() {
        errorMessage.clear();
        auto result = networkClient.post(
            httpURL,
            "/game/rooms",
            nlohmann::json::object()
        );
        if (!result.has_value()) {
            errorMessage = "无法连接服务器";
            return {};
        }
        try {
            return result->at("rooms").get<std::vector<std::string>>();
        }
        catch (const nlohmann::json::exception&) {
            errorMessage = "无法连接服务器";
            return {};
        }
    }

    bool isLoggedIn() const {
        return !token.empty();
    }

    RemoteGameSession* getRemoteSession() {
        return dynamic_cast<RemoteGameSession*>(session.get());
    }

    RemoteGameSession* startRemoteGame() {
        if (!isLoggedIn()) {
            return nullptr;
        }
        if (auto* remote = getRemoteSession()) {
            if (remote->isConnected()) {
                return remote;
            }
            exitGame();
        }
        if (hasSession()) {
            return nullptr;
        }
        auto remote = std::make_unique<RemoteGameSession>();
        if (!remote->connect(wsURL, token)) {
            return nullptr;
        }
        session = std::move(remote);
        return getRemoteSession();
    }

    void update(float dt) {
        if (auto* remote = getRemoteSession()) {
            remote->update(dt);
        }
    }
};
} // namespace game::client

#endif
