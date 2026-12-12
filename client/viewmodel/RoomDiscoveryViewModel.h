// RoomDiscoveryViewModel.h

#ifndef ROOM_DISCOVERY_VIEWMODEL_H
#define ROOM_DISCOVERY_VIEWMODEL_H

#include <string>
#include <vector>

#include "viewmodel/GameContext.h"
#include "viewmodel/ObservableViewModel.h"
#include "viewmodel/RemoteGameSession.h"

namespace game::client {

class RoomDiscoveryViewModel : public ObservableViewModel {
public:
    enum class PendingAction {
        NONE,
        CREATE_ROOM,
        JOIN_ROOM
    };

private:
    GameContext& context;
    std::vector<std::string> rooms;
    std::string filterKeyword;
    std::string selectedRoomID;
    int selectedCharacterID = 1;
    std::string statusMessage;

    PendingAction pendingAction = PendingAction::NONE;
    std::string pendingJoinRoomID;

    bool lastConnected = false;
    bool lastAuthenticated = false;
    std::string lastRoomID;
    RoomStatus lastRoomStatus = RoomStatus::NONE;
    int lastRejectionCount = 0;

    bool ensureRemoteConnected();
    void resetRemoteSnapshot();

public:
    explicit RoomDiscoveryViewModel(GameContext& context);

    bool refreshRooms();
    const std::vector<std::string>& getRooms() const;
    std::vector<std::string> getFilteredRooms() const;

    void setFilterKeyword(const std::string& keyword);
    const std::string& getFilterKeyword() const;

    void selectRoom(const std::string& roomID);
    const std::string& getSelectedRoomID() const;

    void selectCharacter(int characterID);
    int getSelectedCharacterID() const;

    const std::string& getStatusMessage() const;
    void setStatusMessage(const std::string& message);

    bool isLoggedIn() const;
    RemoteGameSession* getRemoteSessionPtr() const;
    bool isRemoteConnected() const;
    bool isRemoteAuthenticated() const;
    std::string getCurrentRoomID() const;
    RoomStatus getCurrentRoomStatus() const;

    bool createRoom();
    bool joinRoom(const std::string& roomID);
    bool leaveRoom();
    void resetPending();
    bool pollRemote();
};

} // namespace game::client

#endif
