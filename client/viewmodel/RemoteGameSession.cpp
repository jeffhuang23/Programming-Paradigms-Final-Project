// RemoteGameSession.cpp
// https://chatgpt.com/s/t_6b1a731469fc819193e05434b9a93020
// handelMessage() 函数为 ChatGPT 直接生成，经人工核验后直接使用
// rejectionCount 及 getRejectionCount() 拒绝计数反馈逻辑由 Antigravity (Gemini) 辅助补充，解决服务端返回 status == 0 时前端无提示问题，经人工审核与联机实测更正后使用（详见 docs/ai-records/009-dev-chat-transcript.md）

#include "viewmodel/RemoteGameSession.h"
#include "viewmodel/state/BattleState.h"
#include "viewmodel/state/StateParser.h"
#include "viewmodel/RemoteGameSession.h"
#include "viewmodel/state/StateParser.h"

#include <nlohmann/json.hpp>

#include <iostream>
#include <stdexcept>
#include <utility>
namespace game::client {
BattleViewModel& RemoteGameSession::getBattleViewModel() {
    return battleVM;
}

bool RemoteGameSession::connect(const std::string& url, const std::string& token) {
    disconnect();
    if (!networkClient.connect(url)) {
        return false;
    }
    if (!networkClient.send(token)) {
        disconnect();
        return false;
    }
    return true;
}

void RemoteGameSession::disconnect() {
    networkClient.disconnect();
    networkClient.getMessage();
    userID = -1;
    roomID.clear();
    roomStatus = RoomStatus::NONE;
    lastRevision = -1;
    rejectionCount = 0;
    battleVM.clearPending();
    battleVM.updateState(BattleState());
}

bool RemoteGameSession::isConnected() {
    return networkClient.isConnected();
}

bool RemoteGameSession::isAuthenticated() const {
    return userID != -1;
}

bool RemoteGameSession::createRoom(int characterID) {
    nlohmann::json message = {
        {"cmd", "create_room"},
        {"data", {{"character", characterID}}}
    };
    return networkClient.send(message.dump());
}

bool RemoteGameSession::joinRoom(const std::string& roomID, int characterID) {
    nlohmann::json message = {
        {"cmd", "join_room"},
        {"data", {{"room_id", roomID}, {"character", characterID}}}
    };
    return networkClient.send(message.dump());
}

bool RemoteGameSession::leaveRoom() {
    nlohmann::json message = {
        {"cmd", "leave_room"},
        {"data", nlohmann::json::object()}
    };
    return networkClient.send(message.dump());
}

int RemoteGameSession::getUserID() const {
    return userID;
}

std::string RemoteGameSession::getRoomID() const {
    return roomID;
}

RoomStatus RemoteGameSession::getRoomStatus() const {
    return roomStatus;
}

int RemoteGameSession::getRejectionCount() const {
    return rejectionCount;
}

void RemoteGameSession::update() {
    auto messages = networkClient.getMessage();

    for (const auto& message : messages) {
        try {
            handleMessage(nlohmann::json::parse(message));
        }
        catch (const nlohmann::json::exception& e) {
            std::cerr << e.what() << std::endl;
            disconnect();
            return;
        }
        catch (const std::invalid_argument& e) {
            std::cerr << e.what() << std::endl;
            disconnect();
            return;
        }
    }
    if (!networkClient.isConnected() &&
        (userID != -1 || !roomID.empty())) {
        disconnect();
    }
}

void RemoteGameSession::handleMessage(const nlohmann::json& message) {
    if (message.contains("type")) {
        std::string type = message.at("type").get<std::string>();
        if (type == "state") {
            int revision = message.at("revision").get<int>();
            if (revision <= lastRevision) {
                return;
            }
            std::string newRoomID = message.at("room_id").get<std::string>();
            std::string status = message.at("status").get<std::string>();
            RoomStatus newRoomStatus;
            if (status == "WAITING") {
                newRoomStatus = RoomStatus::WAITING;
            }
            else if (status == "PLAYING") {
                newRoomStatus = RoomStatus::PLAYING;
            }
            else if (status == "PAUSED") {
                newRoomStatus = RoomStatus::PAUSED;
            }
            else if (status == "FINISHED") {
                newRoomStatus = RoomStatus::FINISHED;
            }
            else {
                throw std::invalid_argument("Unknown room status");
            }
            BattleState newState{};
            if (!message.at("battle").is_null()) {
                newState = deserializeBattle(
                    message.at("battle"),
                    userID
                );
            }
            newState.paused = newRoomStatus == RoomStatus::PAUSED;
            roomID = newRoomID;
            roomStatus = newRoomStatus;
            lastRevision = revision;
            battleVM.updateState(std::move(newState));
        }
        else if (type == "room_closed") {
            int revision = message.at("revision").get<int>();
            if (revision <= lastRevision) {
                return;
            }
            std::string closedRoomID =
                message.at("room_id").get<std::string>();
            lastRevision = revision;
            if (roomID == closedRoomID) {
                roomID.clear();
                roomStatus = RoomStatus::NONE;
                battleVM.clearPending();
                battleVM.updateState(BattleState{});
            }
        }
        else if (type == "battle_ack") {
            battleVM.clearPending();
        }
    }
    else if (message.contains("status")) {
        int status = message.at("status").get<int>();
        if (status == 1) {
            if (message.contains("user_id")) {
                userID = message.at("user_id").get<int>();
            }
            else if (message.contains("room_id") && roomID.empty()) {
                roomID = message.at("room_id").get<std::string>();
                roomStatus = RoomStatus::WAITING;
            }
        }
        else if (status == 0) {
            ++rejectionCount;
            std::cerr << "Server rejected operation" << std::endl;
        }
    }
}

} // namespace game::client