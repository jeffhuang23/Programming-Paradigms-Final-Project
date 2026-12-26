// Room.cpp

#include <algorithm>
#include <iterator>
#include <memory>
#include <utility>
#include <vector>

#include "adventure/Encounter.h"
#include "battle/Battle.h"
#include "data/GameDatabase.h"
#include "enemy/Enemy.h"
#include "entity/Player.h"
#include "player/Ironclad.h"
#include "player/Mage.h"
#include "player/Silent.h"
#include "player/Watcher.h"
#include "room/Room.h"

namespace game::server {
static auto generatePlayer(int playerID, int characterID, const core::GameDatabase& gameDatabase) {
    std::unique_ptr<core::Player> player;
    const auto& definition = gameDatabase.getPlayerDefinition(characterID);
    if (characterID == 1) {
        player = std::make_unique<core::Ironclad>(definition, gameDatabase);
    }
    else if (characterID == 2) {
        player = std::make_unique<core::Silent>(definition, gameDatabase);
    }
    else if (characterID == 3) {
        player = std::make_unique<core::Mage>(definition, gameDatabase);
    }
    else if (characterID == 4) {
        player = std::make_unique<core::Watcher>(definition, gameDatabase);
    }
    return std::make_pair(playerID, std::move(player));
}

Room::Room(const core::GameDatabase& gameDatabase, const std::string& id, int playerID, int characterID)
    : id(id),
      gameDatabase(gameDatabase),
      status(RoomStatus::WAITING),
      players(),
      battle(nullptr) {
    players.push_back(generatePlayer(playerID, characterID, gameDatabase));
}

int Room::getPlayerIndex(int playerID) const {
    for (int i = 0; i < static_cast<int>(players.size()); i++) {
        if (playerID == players[i].first) {
            return i;
        }
    }
    return -1;
}

bool Room::addPlayer(int playerID, int characterID) {
    if (status != RoomStatus::WAITING || players.size() >= 2) {
        return false;
    }
    players.push_back(generatePlayer(playerID, characterID, gameDatabase));
    startBattle();
    status = RoomStatus::PLAYING;
    return true;
}

void Room::startBattle() {
    core::Encounter encounter(gameDatabase.getEncounterDefinition(4)); // boss战的序号是4
    std::vector<core::Player*> playerVector;
    std::transform(
        players.begin(),
        players.end(),
        std::back_inserter(playerVector),
        [](const auto& player) {
            return player.second.get();
        }
    );
    int enemyid = (encounter.getEnemyID())[0];
    auto enemy = core::Enemy(gameDatabase.getEnemyDefinition(enemyid), true);
    battle = std::make_unique<core::Battle>(playerVector, std::vector<core::Enemy>{enemy});
    battle->startBattle();
}

bool Room::playCard(int playerID, int cardIndex, int targetIndex) {
    if (status != RoomStatus::PLAYING) {
        return false;
    }
    if (int playerIndex = getPlayerIndex(playerID); playerIndex != -1) {
        bool result = battle->playCard(playerIndex, cardIndex, targetIndex);
        if (result) {
            checkBattleStatus();
        }
        return result;
    }
    return false;
}

void Room::checkBattleStatus() {
    if (auto result = battle->getResult(); result != core::BattleResult::ONGOING) {
        status = RoomStatus::FINISHED;
    }
}

bool Room::discardCard(int playerID, int cardIndex) {
    if (status != RoomStatus::PLAYING) {
        return false;
    }
    if (int playerIndex = getPlayerIndex(playerID); playerIndex != -1) {
        return battle->discardCard(playerIndex, cardIndex);
    }
    return false;
}

bool Room::endTurn(int playerID) {
    if (status != RoomStatus::PLAYING) {
        return false;
    }
    if (int playerIndex = getPlayerIndex(playerID); playerIndex != -1) {
        bool result = battle->endTurn(playerIndex);
        if (result) {
            checkBattleStatus();
        }
        return result;
    }
    return false;
}

void Room::pause() {
    if (status == RoomStatus::PLAYING) {
        status = RoomStatus::PAUSED;
    }
}

void Room::resume() {
    if (status == RoomStatus::PAUSED) {
        status = RoomStatus::PLAYING;
    }
}

std::vector<int> Room::getPlayerIDs() const {
    std::vector<int> ids;
    std::transform(
        players.begin(),
        players.end(),
        std::back_inserter(ids),
        [](const auto& player) {
            return player.first;
        }
    );
    return ids;
}

const core::Battle* Room::getBattle() const {
    return battle.get();
}

const std::string& Room::getID() const {
    return id;
}

RoomStatus Room::getStatus() const {
    return status;
}
} // namespace game::server
