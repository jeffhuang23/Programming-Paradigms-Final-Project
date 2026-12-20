// RoomDiscoveryViewModel.cpp
// pollRemote() 及断线重连状态流转由 Antigravity (Gemini) 辅助生成；联机实测发现退房后旧房间残留列表及服务端拒绝无提示问题，补充 rejectionCount 监听与 syncRoomsSilently() 静默刷新，经人工审核与实测更正后使用（详见 docs/ai-records/009-dev-chat-transcript.md）

#include "viewmodel/RoomDiscoveryViewModel.h"

#include <algorithm>
#include <cctype>

namespace game::client {

namespace {

std::string trimCopy(const std::string& input) {
    std::size_t start = 0;
    while (start < input.size() && std::isspace(static_cast<unsigned char>(input[start]))) {
        ++start;
    }
    std::size_t end = input.size();
    while (end > start && std::isspace(static_cast<unsigned char>(input[end - 1]))) {
        --end;
    }
    return input.substr(start, end - start);
}

} // namespace

RoomDiscoveryViewModel::RoomDiscoveryViewModel(GameContext& context)
    : context(context) {
}

void RoomDiscoveryViewModel::resetRemoteSnapshot() {
    if (auto* remote = getRemoteSessionPtr()) {
        lastConnected = remote->isConnected();
        lastAuthenticated = remote->isAuthenticated();
        lastRoomID = remote->getRoomID();
        lastRoomStatus = remote->getRoomStatus();
        lastRejectionCount = remote->getRejectionCount();
    }
    else {
        lastConnected = false;
        lastAuthenticated = false;
        lastRoomID.clear();
        lastRoomStatus = RoomStatus::NONE;
        lastRejectionCount = 0;
    }
}

bool RoomDiscoveryViewModel::refreshRooms() {
    auto fetched = context.getRooms();
    const std::string err = context.getErrorMessage();
    if (!err.empty()) {
        statusMessage = err;
        notifyChange();
        return false;
    }

    rooms = std::move(fetched);
    if (!selectedRoomID.empty() &&
        std::find(rooms.begin(), rooms.end(), selectedRoomID) == rooms.end()) {
        selectedRoomID.clear();
    }

    if (rooms.empty()) {
        statusMessage = "当前暂无等待中的房间，你可以创建一个新房间";
    }
    else {
        statusMessage = "已刷新：发现 " + std::to_string(rooms.size()) + " 个可加入房间";
    }
    notifyChange();
    return true;
}

const std::vector<std::string>& RoomDiscoveryViewModel::getRooms() const {
    return rooms;
}

std::vector<std::string> RoomDiscoveryViewModel::getFilteredRooms() const {
    const std::string key = trimCopy(filterKeyword);
    if (key.empty()) {
        return rooms;
    }
    std::vector<std::string> result;
    for (const auto& room : rooms) {
        if (room.find(key) != std::string::npos) {
            result.push_back(room);
        }
    }
    return result;
}

void RoomDiscoveryViewModel::setFilterKeyword(const std::string& keyword) {
    filterKeyword = keyword;
    notifyChange();
}

const std::string& RoomDiscoveryViewModel::getFilterKeyword() const {
    return filterKeyword;
}

void RoomDiscoveryViewModel::selectRoom(const std::string& roomID) {
    selectedRoomID = roomID;
    notifyChange();
}

const std::string& RoomDiscoveryViewModel::getSelectedRoomID() const {
    return selectedRoomID;
}

void RoomDiscoveryViewModel::selectCharacter(int characterID) {
    if (characterID >= 1 && characterID <= 4 && selectedCharacterID != characterID) {
        selectedCharacterID = characterID;
        notifyChange();
    }
}

int RoomDiscoveryViewModel::getSelectedCharacterID() const {
    return selectedCharacterID;
}

const std::string& RoomDiscoveryViewModel::getStatusMessage() const {
    return statusMessage;
}

void RoomDiscoveryViewModel::setStatusMessage(const std::string& message) {
    statusMessage = message;
    notifyChange();
}

std::string RoomDiscoveryViewModel::consumeRoomClosedNotice() {
    std::string msg = std::move(roomClosedNotice);
    roomClosedNotice.clear();
    return msg;
}

bool RoomDiscoveryViewModel::isLoggedIn() const {
    return context.isLoggedIn();
}

RemoteGameSession* RoomDiscoveryViewModel::getRemoteSessionPtr() const {
    if (!context.hasSession()) {
        return nullptr;
    }
    return dynamic_cast<RemoteGameSession*>(&context.getSession());
}

bool RoomDiscoveryViewModel::isRemoteConnected() const {
    if (auto* remote = getRemoteSessionPtr()) {
        return remote->isConnected();
    }
    return false;
}

bool RoomDiscoveryViewModel::isRemoteAuthenticated() const {
    if (auto* remote = getRemoteSessionPtr()) {
        return remote->isAuthenticated();
    }
    return false;
}

std::string RoomDiscoveryViewModel::getCurrentRoomID() const {
    if (auto* remote = getRemoteSessionPtr()) {
        return remote->getRoomID();
    }
    return "";
}

RoomStatus RoomDiscoveryViewModel::getCurrentRoomStatus() const {
    if (auto* remote = getRemoteSessionPtr()) {
        return remote->getRoomStatus();
    }
    return RoomStatus::NONE;
}

bool RoomDiscoveryViewModel::ensureRemoteConnected() {
    if (!context.isLoggedIn()) {
        statusMessage = "游客模式无法使用联机房间，请返回登录页面登录账号";
        notifyChange();
        return false;
    }

    if (auto* remote = getRemoteSessionPtr()) {
        if (remote->isConnected()) {
            return true;
        }
        context.exitGame();
    }
    else if (context.hasSession()) {
        context.exitGame();
    }

    if (!context.startRemoteGame()) {
        statusMessage = "连接联机服务器失败，请稍后重试";
        notifyChange();
        return false;
    }
    resetRemoteSnapshot();
    return true;
}

bool RoomDiscoveryViewModel::createRoom() {
    autoCheckingReconnect = false;
    autoCheckElapsed = 0.0f;
    reconnectPromptPending = false;
    reconnectPromptRoomID.clear();
    reconnectPromptStatus = RoomStatus::NONE;
    decliningReconnect = false;
    declineReconnectElapsed = 0.0f;
    localLeaveRequested = false;
    roomClosedNotice.clear();
    if (!ensureRemoteConnected()) {
        return false;
    }
    auto* remote = getRemoteSessionPtr();
    if (remote == nullptr) {
        return false;
    }

    if (remote->isAuthenticated()) {
        pendingAction = PendingAction::NONE;
        pendingJoinRoomID.clear();
        if (!remote->createRoom(selectedCharacterID)) {
            statusMessage = "发送创建房间请求失败";
            notifyChange();
            return false;
        }
        statusMessage = "正在创建房间...";
    }
    else {
        pendingAction = PendingAction::CREATE_ROOM;
        pendingJoinRoomID.clear();
        statusMessage = "正在验证身份并创建房间...";
    }
    notifyChange();
    return true;
}

bool RoomDiscoveryViewModel::joinRoom(const std::string& roomID) {
    autoCheckingReconnect = false;
    autoCheckElapsed = 0.0f;
    reconnectPromptPending = false;
    reconnectPromptRoomID.clear();
    reconnectPromptStatus = RoomStatus::NONE;
    decliningReconnect = false;
    declineReconnectElapsed = 0.0f;
    localLeaveRequested = false;
    roomClosedNotice.clear();
    const std::string trimmed = trimCopy(roomID);
    if (trimmed.empty()) {
        statusMessage = "请输入或选择一个房间号";
        notifyChange();
        return false;
    }

    if (!ensureRemoteConnected()) {
        return false;
    }
    auto* remote = getRemoteSessionPtr();
    if (remote == nullptr) {
        return false;
    }

    if (remote->isAuthenticated()) {
        pendingAction = PendingAction::NONE;
        pendingJoinRoomID.clear();
        if (!remote->joinRoom(trimmed, selectedCharacterID)) {
            statusMessage = "发送加入房间请求失败";
            notifyChange();
            return false;
        }
        statusMessage = "正在加入房间 " + trimmed + "...";
    }
    else {
        pendingAction = PendingAction::JOIN_ROOM;
        pendingJoinRoomID = trimmed;
        statusMessage = "正在验证身份并加入房间 " + trimmed + "...";
    }
    notifyChange();
    return true;
}

bool RoomDiscoveryViewModel::beginAutoReconnectCheck() {
    if (!context.isLoggedIn()) {
        return false;
    }
    pendingAction = PendingAction::NONE;
    pendingJoinRoomID.clear();
    if (!ensureRemoteConnected()) {
        autoCheckingReconnect = false;
        return false;
    }
    autoCheckingReconnect = true;
    autoCheckElapsed = 0.0f;
    reconnectPromptPending = false;
    reconnectPromptRoomID.clear();
    reconnectPromptStatus = RoomStatus::NONE;
    decliningReconnect = false;
    declineReconnectElapsed = 0.0f;
    localLeaveRequested = false;
    roomClosedNotice.clear();
    return true;
}

bool RoomDiscoveryViewModel::hasReconnectPrompt() const {
    return reconnectPromptPending;
}

bool RoomDiscoveryViewModel::shouldStayInLobbyForReconnect() {
    if (autoCheckingReconnect) {
        if (auto* remote = getRemoteSessionPtr()) {
            if (remote->getRoomStatus() != RoomStatus::NONE && !remote->getRoomID().empty()) {
                autoCheckingReconnect = false;
                reconnectPromptPending = true;
                reconnectPromptRoomID = remote->getRoomID();
                reconnectPromptStatus = remote->getRoomStatus();
            }
        }
    }
    return autoCheckingReconnect || reconnectPromptPending || decliningReconnect;
}

const std::string& RoomDiscoveryViewModel::getReconnectPromptRoomID() const {
    return reconnectPromptRoomID;
}

RoomStatus RoomDiscoveryViewModel::getReconnectPromptStatus() const {
    return reconnectPromptStatus;
}

void RoomDiscoveryViewModel::acceptReconnectPrompt() {
    reconnectPromptPending = false;
    autoCheckingReconnect = false;
}

bool RoomDiscoveryViewModel::declineReconnectPrompt() {
    reconnectPromptPending = false;
    autoCheckingReconnect = false;
    reconnectPromptRoomID.clear();
    reconnectPromptStatus = RoomStatus::NONE;
    auto* remote = getRemoteSessionPtr();
    if (remote != nullptr && !remote->getRoomID().empty()) {
        decliningReconnect = true;
        declineReconnectElapsed = 0.0f;
        localLeaveRequested = true;
        remote->leaveRoom();
        statusMessage = "正在退出原房间...";
    }
    else {
        decliningReconnect = false;
        declineReconnectElapsed = 0.0f;
        statusMessage = "已退出原暂停房间，可创建或加入其他房间";
    }
    notifyChange();
    return true;
}

bool RoomDiscoveryViewModel::leaveRoom() {
    pendingAction = PendingAction::NONE;
    pendingJoinRoomID.clear();
    autoCheckingReconnect = false;
    autoCheckElapsed = 0.0f;
    reconnectPromptPending = false;

    auto* remote = getRemoteSessionPtr();
    if (remote != nullptr && !remote->getRoomID().empty()) {
        localLeaveRequested = true;
        if (!remote->leaveRoom()) {
            localLeaveRequested = false;
            statusMessage = "发送离开房间请求失败";
            notifyChange();
            return false;
        }
        statusMessage = "正在离开房间...";
        notifyChange();
        return true;
    }
    return false;
}

void RoomDiscoveryViewModel::resetPending() {
    pendingAction = PendingAction::NONE;
    pendingJoinRoomID.clear();
    autoCheckingReconnect = false;
    autoCheckElapsed = 0.0f;
    reconnectPromptPending = false;
    reconnectPromptRoomID.clear();
    reconnectPromptStatus = RoomStatus::NONE;
    decliningReconnect = false;
    declineReconnectElapsed = 0.0f;
    localLeaveRequested = false;
    roomClosedNotice.clear();
}

bool RoomDiscoveryViewModel::pollRemote(float dt) {
    auto* remote = getRemoteSessionPtr();
    if (remote == nullptr) {
        return false;
    }

    context.update();

    remote = getRemoteSessionPtr();
    if (remote == nullptr) {
        return false;
    }

    bool changed = false;

    if (remote->isAuthenticated() && pendingAction != PendingAction::NONE) {
        const PendingAction action = pendingAction;
        const std::string targetRoom = pendingJoinRoomID;
        pendingAction = PendingAction::NONE;
        pendingJoinRoomID.clear();

        if (action == PendingAction::CREATE_ROOM) {
            if (remote->createRoom(selectedCharacterID)) {
                statusMessage = "正在创建房间...";
            }
            else {
                statusMessage = "创建房间失败";
            }
            changed = true;
        }
        else if (action == PendingAction::JOIN_ROOM) {
            if (remote->joinRoom(targetRoom, selectedCharacterID)) {
                statusMessage = "正在加入房间 " + targetRoom + "...";
            }
            else {
                statusMessage = "加入房间失败";
            }
            changed = true;
        }
    }

    if (autoCheckingReconnect) {
        if (!remote->isConnected()) {
            autoCheckingReconnect = false;
        }
        else if (remote->getRoomStatus() != RoomStatus::NONE && !remote->getRoomID().empty()) {
            autoCheckingReconnect = false;
            reconnectPromptPending = true;
            reconnectPromptRoomID = remote->getRoomID();
            reconnectPromptStatus = remote->getRoomStatus();
            changed = true;
        }
        else {
            autoCheckElapsed += dt;
            if ((remote->isAuthenticated() && autoCheckElapsed >= 1.0f) ||
                autoCheckElapsed >= 4.0f) {
                autoCheckingReconnect = false;
            }
        }
    }

    auto syncRoomsSilently = [this]() {
        auto fetched = context.getRooms();
        if (context.getErrorMessage().empty()) {
            rooms = std::move(fetched);
            if (!selectedRoomID.empty() &&
                std::find(rooms.begin(), rooms.end(), selectedRoomID) == rooms.end()) {
                selectedRoomID.clear();
            }
        }
    };

    if (decliningReconnect) {
        declineReconnectElapsed += dt;
        if (!remote->isConnected() ||
            (remote->getRoomStatus() == RoomStatus::NONE && remote->getRoomID().empty()) ||
            declineReconnectElapsed >= 5.0f) {
            decliningReconnect = false;
            declineReconnectElapsed = 0.0f;
            syncRoomsSilently();
            statusMessage = "已退出原暂停房间，可创建或加入其他房间";
            changed = true;
        }
    }

    const bool connected = remote->isConnected();
    const bool authenticated = remote->isAuthenticated();
    const std::string roomID = remote->getRoomID();
    const RoomStatus roomStatus = remote->getRoomStatus();
    const int rejectionCount = remote->getRejectionCount();

    if (rejectionCount != lastRejectionCount) {
        lastRejectionCount = rejectionCount;
        syncRoomsSilently();
        statusMessage = "操作被服务器拒绝（房间可能已关闭、已满，或当前账号已在房间中）";
        changed = true;
    }

    if (connected != lastConnected ||
        authenticated != lastAuthenticated ||
        roomID != lastRoomID ||
        roomStatus != lastRoomStatus) {
        if (!connected && lastConnected) {
            autoCheckingReconnect = false;
            reconnectPromptPending = false;
            statusMessage = "与联机服务器的连接已断开";
            pendingAction = PendingAction::NONE;
            pendingJoinRoomID.clear();
        }
        else if (roomStatus != RoomStatus::NONE && !roomID.empty()) {
            if (roomStatus == RoomStatus::WAITING &&
                (lastRoomStatus != RoomStatus::WAITING || lastRoomID != roomID)) {
                statusMessage = "已进入房间 " + roomID + "，等待队友加入...";
            }
        }
        else if (roomStatus == RoomStatus::NONE && lastRoomStatus != RoomStatus::NONE && !lastRoomID.empty()) {
            syncRoomsSilently();
            if (localLeaveRequested) {
                localLeaveRequested = false;
                statusMessage = "已离开房间";
            }
            else {
                roomClosedNotice = "队友已退出对局，当前房间已关闭";
                statusMessage = roomClosedNotice;
            }
        }

        lastConnected = connected;
        lastAuthenticated = authenticated;
        lastRoomID = roomID;
        lastRoomStatus = roomStatus;
        changed = true;
    }

    return changed;
}

} // namespace game::client
