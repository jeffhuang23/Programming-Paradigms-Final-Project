// RoomManager.cpp

#include "room/RoomManager.h"
#include "data/GameDatabase.h"
#include "room/Room.h"
#include <iomanip>
#include <mutex>
#include <optional>
#include <random>
#include <sstream>
#include <string>
#include <utility>
#include <algorithm>
namespace game::server {
RoomManager::RoomManager(const core::GameDatabase& gameDatabase) : gameDatabase(gameDatabase) {
}

std::string RoomManager::generateRoomID() {
    std::uniform_int_distribution<int> dist(0, 999999);
    std::string roomID;
    do {
        std::ostringstream oss;
        oss << std::setfill('0') << std::setw(6) << dist(engine);
        roomID = oss.str();
    } while (rooms.count(roomID));
    return roomID;
}

std::optional<std::string> RoomManager::createRoom(int playerID, int characterID) {
    std::lock_guard<std::mutex> lock(mut);
    if (playerRooms.count(playerID)) {
        return std::nullopt;
    }
    std::string roomID = generateRoomID();
    Room room(gameDatabase, roomID, playerID, characterID);
    rooms.emplace(roomID, std::move(room));
    playerRooms.emplace(playerID, roomID);
    return roomID;
}

bool RoomManager::joinRoom(const std::string& roomID, int playerID, int characterID) {
    std::lock_guard<std::mutex> lock(mut);
    if (playerRooms.count(playerID)) {
        return false;
    }
    if (!rooms.count(roomID)) {
        return false;
    }
    auto &room = rooms.at(roomID);
    if (!room.addPlayer(playerID, characterID)) {
        return false;
    }
    playerRooms.emplace(playerID, roomID);
    if (!allPlayersOnline(room)) {
        room.pause();
    }
    return true;
}

bool RoomManager::leave(int playerID) {
    std::lock_guard<std::mutex> lock(mut);
    if (auto room = findRoomByPlayer(playerID)) {
        std::string roomID = playerRooms.at(playerID);
        auto players = room->getPlayerIDs();
        for (int player : players) {
            playerRooms.erase(player);
            onlinePlayers.erase(player);
        }
        rooms.erase(roomID);
        return true;
    }
    return false;
}

Room* RoomManager::findRoomByPlayer(int playerID) {
    if (!playerRooms.count(playerID)) {
        return nullptr;
    }
    std::string roomID = playerRooms.at(playerID);
    auto& room = rooms.at(roomID);
    return &room;
}

bool RoomManager::playCard(int playerID, int cardIndex, int targetIndex) {
    std::lock_guard<std::mutex> lock(mut);
    if (auto room = findRoomByPlayer(playerID)) {
        return room->playCard(playerID, cardIndex, targetIndex);
    }
    return false;
}

bool RoomManager::discardCard(int playerID, int cardIndex) {
    std::lock_guard<std::mutex> lock(mut);
    if (auto room = findRoomByPlayer(playerID)) {
        return room->discardCard(playerID, cardIndex);
    }
    return false;
}

bool RoomManager::endTurn(int playerID) {
    std::lock_guard<std::mutex> lock(mut);
    if (auto room = findRoomByPlayer(playerID)) {
        return room->endTurn(playerID);
    }
    return false;
}

void RoomManager::onDisconnect(int playerID) {
    std::lock_guard<std::mutex> lock(mut);
    onlinePlayers.erase(playerID);
    if (auto room = findRoomByPlayer(playerID)) {
        room->pause();
    }
}

bool RoomManager::allPlayersOnline(const Room& room) const {
    auto players = room.getPlayerIDs();
    return std::all_of(
        players.begin(),
        players.end(),
        [this](int id) {
            return onlinePlayers.count(id) != 0;
        }
    );
}

void RoomManager::onReconnect(int playerID) {
    std::lock_guard<std::mutex> lock(mut);
    onlinePlayers.insert(playerID);
    if (auto room = findRoomByPlayer(playerID)) {
        auto players = room->getPlayerIDs();
        if (allPlayersOnline(*room)) {
            room->resume();
        }
    }
}
} // namespace game::server