// RemoteGameSession.h
// Codex 按开发者确认的设计拆分连接、房间和异步操作状态，接入 ObservableObject（AI-010）。

#ifndef REMOTE_GAME_SESSION_H
#define REMOTE_GAME_SESSION_H

#include "viewmodel/GameSession.h"
#include "viewmodel/ObservableObject.h"
#include "viewmodel/RemoteBattleViewModel.h"

namespace game::client {

enum class RoomStatus {
    NONE,
    WAITING,
    PLAYING,
    PAUSED,
    FINISHED
};

enum class RoomOperation {
    NONE,
    CREATING,
    JOINING,
    AWAITING_RECONNECT,
    DECLINING_RECONNECT,
    LEAVING,
    EXITING,
    EXITED
};

enum class RoomNotice {
    NONE,
    WAITING,
    LEFT,
    CLOSED,
    REJECTED,
    SEND_FAILED,
    REQUEST_TIMEOUT,
    AUTH_TIMEOUT,
    DISCONNECTED,
    LEAVE_UNCONFIRMED
};

class RemoteGameSession : public GameSession, public ObservableObject {
private:
    enum class ConnectionState {
        DISCONNECTED,
        AUTHENTICATING,
        CHECKING_RECONNECT,
        READY
    };

    NetworkClient networkClient;
    RemoteBattleViewModel battleVM{networkClient};
    ConnectionState connection = ConnectionState::DISCONNECTED;
    int userID = -1;
    int lastRevision = -1;
    std::string roomID;
    RoomStatus roomStatus = RoomStatus::NONE;

    RoomOperation operation = RoomOperation::NONE;
    RoomNotice notice = RoomNotice::NONE;
    float elapsed = 0.0f;
    int requestedCharacterID = 0;
    std::string requestedRoomID;

    void clearRoom();
    void disconnect(RoomNotice reason);
    bool requestRoom(RoomOperation request, const std::string& target, int characterID);
    bool sendRoomRequest();
    bool requestLeave(RoomOperation request);
    bool isLeaving() const;
    bool isEntering() const;
    bool advance(float dt);
    bool handleMessage(const nlohmann::json& message);
    bool applyState(const std::string& id, const nlohmann::json& message);

public:
    BattleViewModel& getBattleViewModel() override;
    bool connect(const std::string& url, const std::string& token);
    bool isConnected() const;
    bool isAuthenticated() const;
    bool isCheckingReconnect() const;
    int getUserID() const;
    const std::string& getRoomID() const;
    RoomStatus getRoomStatus() const;
    RoomOperation getRoomOperation() const;
    RoomNotice takeRoomNotice();

    bool createRoom(int characterID);
    bool joinRoom(const std::string& target, int characterID);
    bool leaveRoom();
    bool exitGame();
    void acceptReconnect();
    bool declineReconnect();
    void update(float dt);
};

} // namespace game::client

#endif
