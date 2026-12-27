// RoomManager.h

#ifndef ROOM_MANAGER_H
#define ROOM_MANAGER_H

#include <mutex>
#include <optional>
#include <random>
#include <string>
#include <unordered_map>
#include <unordered_set>

#include <nlohmann/json.hpp>
#include <nlohmann/json_fwd.hpp>

#include "data/GameDatabase.h"
#include "room/Room.h"

namespace game::server {
class RoomManager {
private:
    const core::GameDatabase& gameDatabase;
    std::unordered_map<std::string, Room> rooms;
    std::unordered_map<int, std::string> playerRooms;
    std::mutex mut;
    std::mt19937 engine{std::random_device{}()};
    std::unordered_set<int> onlinePlayers;
    int stateRevision = 0;

    std::string generateRoomID();
    Room* findRoomByPlayer(int playerID);
    bool allPlayersOnline(const Room& room) const;

public:
    RoomManager(const core::GameDatabase& gameDatabase);
    std::optional<std::string> createRoom(int playerID, int characterID);
    bool joinRoom(const std::string& roomID, int playerID, int characterID);
    std::optional<nlohmann::json> leave(int playerID);
    bool playCard(int playerID, int cardIndex, int targetIndex = -1);
    bool discardCard(int playerID, int cardIndex);
    bool endTurn(int playerID);
    void onDisconnect(int playerID);
    void onReconnect(int playerID);
    std::optional<nlohmann::json> getRoomState(int playerID);
    nlohmann::json listRoom();
};
} // namespace game::server

#endif // ROOM_MANAGER_H
