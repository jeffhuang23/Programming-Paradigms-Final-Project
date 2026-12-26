// Room.h

#ifndef ROOM_H
#define ROOM_H

#include <memory>
#include <string>
#include <utility>
#include <vector>

#include "battle/Battle.h"
#include "data/GameDatabase.h"
#include "entity/Player.h"

namespace game::server {
enum class RoomStatus {
    WAITING,
    PLAYING,
    PAUSED,
    FINISHED
};

class Room {
private:
    std::string id;
    const core::GameDatabase& gameDatabase;
    RoomStatus status;
    std::vector<std::pair<int, std::unique_ptr<core::Player>>> players;
    std::unique_ptr<core::Battle> battle;
    void startBattle();
    void checkBattleStatus();
    int getPlayerIndex(int playerID) const;

public:
    Room(const core::GameDatabase& gameDatabase, const std::string& id, int playerID, int characterID);
    bool addPlayer(int playerID, int characterID);
    bool playCard(int playerID, int cardIndex, int targetIndex = -1);
    bool discardCard(int playerID, int cardIndex);
    bool endTurn(int playerID);
    void pause();
    void resume();
    const std::string& getID() const;
    RoomStatus getStatus() const;
    const core::Battle* getBattle() const;
    std::vector<int> getPlayerIDs() const;
};
} // namespace game::server

#endif // ROOM_H
