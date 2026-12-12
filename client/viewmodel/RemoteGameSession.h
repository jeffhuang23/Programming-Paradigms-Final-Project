// RemoteGameSession.h

#ifndef REMOTE_GAME_SESSION_H
#define REMOTE_GAME_SESSION_H

#include "viewmodel/GameSession.h"
#include "viewmodel/RemoteBattleViewModel.h"
namespace game::client {
enum class RoomStatus {
    NONE,
    WAITING,
    PLAYING,
    PAUSED,
    FINISHED
};

class RemoteGameSession: public GameSession{
private:
    NetworkClient networkClient;
    RemoteBattleViewModel battleVM{networkClient};
    int userID = -1;
    std::string roomID;
    RoomStatus roomStatus = RoomStatus::NONE;
    int lastRevision = -1;
    int rejectionCount = 0;
    void handleMessage(const nlohmann::json& message);

public:
    BattleViewModel& getBattleViewModel() override;
    bool connect(const std::string& url, const std::string& token);
    void disconnect();
    bool isConnected();
    bool isAuthenticated() const;
    bool createRoom(int characterID);
    bool joinRoom(const std::string& roomID, int characterID);
    bool leaveRoom();
    int getUserID() const;
    std::string getRoomID() const;
    RoomStatus getRoomStatus() const;
    int getRejectionCount() const;
    void update();
};
}

#endif