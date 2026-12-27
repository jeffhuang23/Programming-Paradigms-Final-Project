// RoomManager.cpp

// https://chatgpt.com/s/t_6b1973f64fbc819181ab6e122ed8e42a
// https://chatgpt.com/s/t_6b1973d230288191addf5bb759deae9d
// https://chatgpt.com/s/t_6b19743774148191ade82824dcb69cd6
// json 序列化函数均为 ChatGPT 生成，经过人工核验后进行使用
// 其中 ChatGPT 对于成员变量 revision 使用 std::uint_64 类型经人工审核认为没有必要，改为使用 int

#include <algorithm>
#include <iomanip>
#include <mutex>
#include <optional>
#include <random>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

#include <nlohmann/json.hpp>
#include <nlohmann/json_fwd.hpp>

#include "battle/Battle.h"
#include "card/Card.h"
#include "data/GameDatabase.h"
#include "enemy/Enemy.h"
#include "entity/Character.h"
#include "entity/Player.h"
#include "player/Mage.h"
#include "player/Silent.h"
#include "player/Watcher.h"
#include "room/Room.h"
#include "room/RoomManager.h"

namespace game::server {
static nlohmann::json serializeCharacter(const core::Character& character) {
    return {
        {"id", character.getId()},
        {"name", character.getName()},
        {"asset", character.getAsset()},
        {"current_hp", character.getCurrentHP()},
        {"max_hp", character.getMaxHP()},
        {"block", character.getBlock()},
        {"strength", character.getStrength()},
        {"weak", character.getWeak()},
        {"vulnerable", character.getVulnerable()},
        {"poison", character.getPoison()},
        {"alive", character.isAlive()}
    };
}

static nlohmann::json serializeCard(const core::CardInstance& card) {
    return {
        {"id", card.getId()},
        {"name", card.getName() + (card.isUpgraded() ? "+" : "")},
        {"asset", card.getAsset()},
        {"description", card.getDescription()},
        {"cost", card.getCostType() == core::CostType::ALL_ENERGY
                     ? "X"
                     : std::to_string(card.getCost())},
        {"type", static_cast<int>(card.getCardType())},
        {"exhaust", card.shouldExhaust()}
    };
}

static nlohmann::json serializePlayer(const core::Player& player) {
    auto state = serializeCharacter(player);
    state["energy"] = player.getEnergy();
    state["attack_times"] = player.getAttackTimes();
    state["next_energy_penalty"] = player.getNextEnergyPenalty();
    nlohmann::json special = nlohmann::json::object();
    if (auto silent = dynamic_cast<const core::Silent*>(&player)) {
        special["infinite_blade"] = silent->getInfiniteBlade();
    }
    else if (auto mage = dynamic_cast<const core::Mage*>(&player)) {
        special["marks"] = nlohmann::json::array();
        for (auto mark : mage->getMarks()) {
            special["marks"].push_back(static_cast<int>(mark));
        }
        special["static_discharge"] = mage->getStaticDischarge();
    }
    else if (auto watcher = dynamic_cast<const core::Watcher*>(&player)) {
        special["status"] = static_cast<int>(watcher->getStatus());
        special["status_change_time"] = watcher->getStatusChangeTime();
    }
    state["special_state"] = std::move(special);
    state["hand"] = nlohmann::json::array();
    for (const auto& card : player.getHand()) {
        state["hand"].push_back(serializeCard(card));
    }
    state["draw_pile_size"] = player.getDrawPileSize();
    state["discard_pile_size"] = player.getDiscardPileSize();
    state["pending_discard_count"] = player.getPendingDiscardCount();
    return state;
}

static nlohmann::json serializeEnemy(const core::Enemy& enemy) {
    auto state = serializeCharacter(enemy);
    state["enraged"] = enemy.isEnraged();
    state["effects"] = nlohmann::json::array();
    for (const auto& effect : enemy.getCurrentAction()) {
        std::ostringstream description;
        switch (effect.getType()) {
        case core::EffectType::DAMAGE:
            description << "伤害";
            break;
        case core::EffectType::BLOCK:
            description << "护盾";
            break;
        case core::EffectType::HEAL:
            description << "治疗";
            break;
        case core::EffectType::STRENGTH:
            description << "力量";
            break;
        case core::EffectType::WEAK:
            description << "虚弱";
            break;
        case core::EffectType::VULNERABLE:
            description << "易伤";
            break;
        case core::EffectType::POISON:
            description << "中毒";
            break;
        case core::EffectType::REDUCE_ENERGY:
            description << "减少能量";
            break;
        default:
            description << "Effect(" << static_cast<int>(effect.getType()) << ")";
            break;
        }
        description << " " << effect.getValue();
        if (effect.getRepeat() == core::RepeatType::TRIPLE) {
            description << " x3";
        }
        state["effects"].push_back(nlohmann::json::array({static_cast<int>(effect.getType()), description.str()}));
    }
    return state;
}

RoomManager::RoomManager(const core::GameDatabase& gameDatabase) : gameDatabase(gameDatabase) {
}

std::optional<nlohmann::json> RoomManager::getRoomState(int playerID) {
    std::lock_guard<std::mutex> lock(mut);
    auto room = findRoomByPlayer(playerID);
    if (!room) {
        return std::nullopt;
    }
    nlohmann::json state;
    state["type"] = "state";
    state["room_id"] = room->getID();
    state["revision"] = ++stateRevision;
    switch (room->getStatus()) {
    case RoomStatus::WAITING:
        state["status"] = "WAITING";
        break;
    case RoomStatus::PLAYING:
        state["status"] = "PLAYING";
        break;
    case RoomStatus::PAUSED:
        state["status"] = "PAUSED";
        break;
    case RoomStatus::FINISHED:
        state["status"] = "FINISHED";
        break;
    }
    auto playerIDs = room->getPlayerIDs();
    // 房间成员信息，包括等待阶段
    state["members"] = nlohmann::json::array();
    for (int id : playerIDs) {
        state["members"].push_back({{"user_id", id}, {"online", onlinePlayers.count(id) != 0}});
    }
    // 等待阶段尚未创建 Battle
    auto battle = room->getBattle();
    if (!battle) {
        state["battle"] = nullptr;
        return state;
    }
    nlohmann::json battleState;
    battleState["round"] = battle->getRound();
    switch (battle->getResult()) {
    case core::BattleResult::ONGOING:
        battleState["result"] = "ONGOING";
        break;
    case core::BattleResult::WIN:
        battleState["result"] = "WIN";
        break;
    case core::BattleResult::LOSE:
        battleState["result"] = "LOSE";
        break;
    }
    // 玩家状态
    battleState["players"] = nlohmann::json::array();
    for (int i = 0; i < battle->getPlayerCount(); ++i) {
        auto playerState = serializePlayer(battle->getPlayer(i));
        playerState["user_id"] = playerIDs[i];
        playerState["online"] = onlinePlayers.count(playerIDs[i]) != 0;
        playerState["is_end"] = battle->isPlayerEnd(i);
        battleState["players"].push_back(std::move(playerState));
    }
    // 敌人状态
    battleState["enemies"] = nlohmann::json::array();
    const auto& enemies = battle->getEnemies();
    for (int i = 0; i < static_cast<int>(enemies.size()); ++i) {
        auto enemyState = serializeEnemy(enemies[i]);
        enemyState["target_index"] = battle->getEnemyTargetIndex(i);
        battleState["enemies"].push_back(std::move(enemyState));
    }
    state["battle"] = std::move(battleState);
    return state;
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
    if (characterID < 1 || characterID > 4) {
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
    if (characterID < 1 || characterID > 4) {
        return false;
    }
    auto& room = rooms.at(roomID);
    if (!room.addPlayer(playerID, characterID)) {
        return false;
    }
    playerRooms.emplace(playerID, roomID);
    if (!allPlayersOnline(room)) {
        room.pause();
    }
    return true;
}

std::optional<nlohmann::json> RoomManager::leave(int playerID) {
    std::lock_guard<std::mutex> lock(mut);
    if (auto room = findRoomByPlayer(playerID)) {
        std::string roomID = playerRooms.at(playerID);
        auto players = room->getPlayerIDs();
        nlohmann::json result = {
            {"type", "room_closed"},
            {"room_id", roomID},
            {"revision", ++stateRevision},
            {"members", players}
        };
        for (int player : players) {
            playerRooms.erase(player);
        }
        rooms.erase(roomID);
        return result;
    }
    return std::nullopt;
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
        auto players = room->getPlayerIDs();
        bool anyOnline = std::any_of(
            players.begin(),
            players.end(),
            [this](int id) {
                return onlinePlayers.count(id) != 0;
            }
        );
        if (!anyOnline) {
            std::string roomID = room->getID();
            for (int p : players) {
                playerRooms.erase(p);
            }
            rooms.erase(roomID);
        }
        else {
            room->pause();
        }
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

nlohmann::json RoomManager::listRoom() {
    std::lock_guard<std::mutex> lock(mut);
    auto result = nlohmann::json::array();
    for (auto& [id, room] : rooms) {
        if (room.getStatus() == RoomStatus::WAITING && allPlayersOnline(room)) {
            result.push_back(id);
        }
    }
    return {{"rooms", result}};
}
} // namespace game::server
