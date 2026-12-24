// RemoteGameSession.cpp
// 初版 handleMessage() 由 ChatGPT 生成，经人工核验后采用。
// https://chatgpt.com/s/t_6b1a731469fc819193e05434b9a93020
// 原拒绝计数反馈由 Antigravity (Gemini) 辅助补充，经人工审核与联机实测修正（AI-009）。
// Codex 重构消息处理，以 RoomNotice 替代拒绝计数，整合房间操作、重连和批量通知（详见 docs/ai-records/010-remote-session-refactoring.md）。

#include "viewmodel/RemoteGameSession.h"
#include "viewmodel/state/StateParser.h"

#include <iostream>
#include <stdexcept>
#include <utility>

namespace game::client {
namespace {
constexpr float authTimeout = 4.0f;
constexpr float reconnectWindow = 1.0f;
constexpr float operationTimeout = 5.0f;

RoomStatus parseRoomStatus(const std::string& status) {
    if (status == "WAITING") {
        return RoomStatus::WAITING;
    }
    if (status == "PLAYING") {
        return RoomStatus::PLAYING;
    }
    if (status == "PAUSED") {
        return RoomStatus::PAUSED;
    }
    if (status == "FINISHED") {
        return RoomStatus::FINISHED;
    }
    throw std::invalid_argument("Unknown room status");
}
} // namespace

BattleViewModel& RemoteGameSession::getBattleViewModel() {
    return battleVM;
}

bool RemoteGameSession::connect(const std::string& url, const std::string& token) {
    disconnect(RoomNotice::NONE);
    if (!networkClient.connect(url) || !networkClient.send(token)) {
        networkClient.disconnect();
        return false;
    }
    connection = ConnectionState::AUTHENTICATING;
    return true;
}

void RemoteGameSession::clearRoom() {
    roomID.clear();
    roomStatus = RoomStatus::NONE;
    operation = RoomOperation::NONE;
    requestedRoomID.clear();
    battleVM.clearPending();
    battleVM.updateState({});
}

void RemoteGameSession::disconnect(RoomNotice reason) {
    networkClient.disconnect();
    connection = ConnectionState::DISCONNECTED;
    userID = -1;
    lastRevision = -1;
    elapsed = 0.0f;
    clearRoom();
    notice = reason;
}

bool RemoteGameSession::isConnected() const {
    return connection != ConnectionState::DISCONNECTED;
}

bool RemoteGameSession::isAuthenticated() const {
    return userID != -1;
}

bool RemoteGameSession::isCheckingReconnect() const {
    return connection == ConnectionState::CHECKING_RECONNECT;
}

int RemoteGameSession::getUserID() const {
    return userID;
}

const std::string& RemoteGameSession::getRoomID() const {
    return roomID;
}

RoomStatus RemoteGameSession::getRoomStatus() const {
    return roomStatus;
}

RoomOperation RemoteGameSession::getRoomOperation() const {
    return operation;
}

RoomNotice RemoteGameSession::takeRoomNotice() {
    return std::exchange(notice, RoomNotice::NONE);
}

bool RemoteGameSession::createRoom(int characterID) {
    return requestRoom(RoomOperation::CREATING, {}, characterID);
}

bool RemoteGameSession::joinRoom(const std::string& target, int characterID) {
    return !target.empty() && requestRoom(RoomOperation::JOINING, target, characterID);
}

bool RemoteGameSession::requestRoom(RoomOperation request, const std::string& target, int characterID) {
    if (!isConnected() || !roomID.empty() || operation != RoomOperation::NONE) {
        return false;
    }
    operation = request;
    notice = RoomNotice::NONE;
    requestedRoomID = target;
    requestedCharacterID = characterID;
    // 认证和恢复检查期间只保留本次选择，不重置连接阶段的计时。
    const bool accepted = connection != ConnectionState::READY || sendRoomRequest();
    notifyChange();
    return accepted;
}

bool RemoteGameSession::sendRoomRequest() {
    elapsed = 0.0f;
    nlohmann::json message = {
        {"cmd", operation == RoomOperation::CREATING ? "create_room" : "join_room"},
        {"data", {{"character", requestedCharacterID}}}
    };
    if (operation == RoomOperation::JOINING) {
        message["data"]["room_id"] = requestedRoomID;
    }
    if (networkClient.send(message.dump())) {
        return true;
    }
    operation = RoomOperation::NONE;
    notice = RoomNotice::SEND_FAILED;
    return false;
}

void RemoteGameSession::acceptReconnect() {
    if (operation == RoomOperation::AWAITING_RECONNECT) {
        operation = RoomOperation::NONE;
        notice = RoomNotice::NONE;
        notifyChange();
    }
}

bool RemoteGameSession::declineReconnect() {
    return requestLeave(RoomOperation::DECLINING_RECONNECT);
}

bool RemoteGameSession::leaveRoom() {
    return requestLeave(RoomOperation::LEAVING);
}

bool RemoteGameSession::exitGame() {
    return requestLeave(RoomOperation::EXITING);
}

bool RemoteGameSession::isEntering() const {
    return operation == RoomOperation::CREATING || operation == RoomOperation::JOINING;
}

bool RemoteGameSession::isLeaving() const {
    return operation == RoomOperation::LEAVING ||
           operation == RoomOperation::DECLINING_RECONNECT ||
           operation == RoomOperation::EXITING;
}

bool RemoteGameSession::requestLeave(RoomOperation request) {
    const auto expected = request == RoomOperation::DECLINING_RECONNECT
        ? RoomOperation::AWAITING_RECONNECT : RoomOperation::NONE;
    if (roomID.empty() || operation != expected) {
        return false;
    }
    const bool sent = networkClient.send(R"({"cmd":"leave_room","data":{}})");
    if (sent) {
        operation = request;
        elapsed = 0.0f;
        notice = RoomNotice::NONE;
    }
    else {
        notice = RoomNotice::SEND_FAILED;
    }
    notifyChange();
    return sent;
}

bool RemoteGameSession::advance(float dt) {
    if (connection == ConnectionState::AUTHENTICATING) {
        elapsed += dt;
        if (elapsed >= authTimeout) {
            disconnect(RoomNotice::AUTH_TIMEOUT);
            return true;
        }
        return false;
    }
    if (isCheckingReconnect()) {
        elapsed += dt;
        if (elapsed < reconnectWindow) {
            return false;
        }
        connection = ConnectionState::READY;
        if (isEntering()) {
            sendRoomRequest();
            return true;
        }
        return false;
    }
    if (!isLeaving() && !isEntering()) {
        return false;
    }
    elapsed += dt;
    if (elapsed < operationTimeout) {
        return false;
    }
    notice = isLeaving() ? RoomNotice::LEAVE_UNCONFIRMED : RoomNotice::REQUEST_TIMEOUT;
    operation = operation == RoomOperation::DECLINING_RECONNECT
        ? RoomOperation::AWAITING_RECONNECT : RoomOperation::NONE;
    return true;
}

void RemoteGameSession::update(float dt) {
    if (!isConnected() || operation == RoomOperation::EXITED) {
        return;
    }
    bool changed = false;
    const bool wasAuthenticated = isAuthenticated();
    bool invalidMessage = false;
    try {
        for (const auto& message : networkClient.getMessage()) {
            changed |= handleMessage(nlohmann::json::parse(message));
        }
    }
    catch (const nlohmann::json::exception& e) {
        std::cerr << e.what() << std::endl;
        invalidMessage = true;
    }
    catch (const std::invalid_argument& e) {
        std::cerr << e.what() << std::endl;
        invalidMessage = true;
    }

    if (operation != RoomOperation::EXITED && (invalidMessage || !networkClient.isConnected())) {
        disconnect(isLeaving() ? RoomNotice::LEAVE_UNCONFIRMED : RoomNotice::DISCONNECTED);
        changed = true;
    }
    else if (wasAuthenticated || !isAuthenticated()) {
        // 从收到认证回复起等待恢复消息，不能把认证耗时计入恢复窗口。
        changed |= advance(dt);
    }
    if (changed) {
        notifyChange();
    }
}

bool RemoteGameSession::handleMessage(const nlohmann::json& message) {
    if (operation == RoomOperation::EXITED) {
        return false;
    }
    if (message.contains("type")) {
        const auto type = message.at("type").get<std::string>();
        if (type == "battle_ack") {
            return battleVM.clearPending();
        }
        if (type != "state" && type != "room_closed") {
            return false;
        }
        const int revision = message.at("revision").get<int>();
        if (revision <= lastRevision) {
            return false;
        }
        const auto id = message.at("room_id").get<std::string>();
        if (id.empty() || (!roomID.empty() && roomID != id)) {
            return false;
        }
        lastRevision = revision;
        if (type == "state") {
            return applyState(id, message);
        }
        if (roomID.empty()) {
            return false;
        }
        const bool exiting = operation == RoomOperation::EXITING;
        notice = isLeaving() ? RoomNotice::LEFT : RoomNotice::CLOSED;
        clearRoom();
        if (exiting) {
            operation = RoomOperation::EXITED;
        }
        return true;
    }

    const int status = message.value("status", -1);
    if (status == 0) {
        // 拒绝消息没有命令 ID。仅释放已发出且没有战斗请求竞争的建房/入房请求。
        // 退房仍等待 room_closed，战斗仍等待 battle_ack。
        if (connection == ConnectionState::READY && isEntering() && !battleVM.isPending()) {
            operation = RoomOperation::NONE;
        }
        if (notice == RoomNotice::LEFT || notice == RoomNotice::CLOSED) {
            return false;
        }
        return std::exchange(notice, RoomNotice::REJECTED) != RoomNotice::REJECTED;
    }
    if (status == 1 && message.contains("user_id") && !isAuthenticated()) {
        userID = message.at("user_id").get<int>();
        connection = ConnectionState::CHECKING_RECONNECT;
        elapsed = 0.0f;
        return true;
    }
    if (status == 1 && message.contains("room_id") && roomID.empty() && isAuthenticated()) {
        roomID = message.at("room_id").get<std::string>();
        roomStatus = RoomStatus::WAITING;
        operation = RoomOperation::NONE;
        notice = RoomNotice::WAITING;
        return true;
    }
    return false;
}

bool RemoteGameSession::applyState(const std::string& id, const nlohmann::json& message) {
    const auto status = parseRoomStatus(message.at("status").get<std::string>());
    const auto& battle = message.at("battle");
    BattleState state;
    if (!battle.is_null()) {
        state = deserializeBattle(battle, userID);
    }
    state.paused = status == RoomStatus::PAUSED;
    const bool battleChanged = battleVM.updateState(std::move(state));
    if (roomID == id && roomStatus == status) {
        return battleChanged;
    }

    if (roomID.empty()) {
        const bool joined = connection == ConnectionState::READY &&
            operation == RoomOperation::JOINING && requestedRoomID == id;
        // 认证回复与恢复广播可能分批到达。尚未发送的请求让位于原房间。
        connection = ConnectionState::READY;
        operation = joined ? RoomOperation::NONE : RoomOperation::AWAITING_RECONNECT;
        requestedRoomID.clear();
        notice = RoomNotice::NONE;
    }
    roomID = id;
    roomStatus = status;
    return true;
}

} // namespace game::client
