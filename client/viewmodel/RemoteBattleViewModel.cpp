// RemoteBattleViewModel.cpp
// Codex 补充战斗状态比较，改由 RemoteGameSession 在批末统一通知（AI-010）。

#include "viewmodel/RemoteBattleViewModel.h"
#include "network/NetworkClient.h"

#include <nlohmann/json.hpp>
#include <algorithm>
#include <tuple>
#include <utility>

namespace game::client {
namespace {
// 服务端每次广播都会递增 revision。直接比较已解析的战斗数据，避免保存第二份快照。
bool sameCharacter(const CharacterState& a, const CharacterState& b) {
    return std::tie(a.id, a.name, a.asset, a.currentHP, a.maxHP, a.block, a.strength,
                    a.weak, a.vulnerable, a.poison, a.alive) ==
           std::tie(b.id, b.name, b.asset, b.currentHP, b.maxHP, b.block, b.strength,
                    b.weak, b.vulnerable, b.poison, b.alive);
}

bool samePlayer(const PlayerState& a, const PlayerState& b) {
    if (!sameCharacter(a, b) || a.specialState.index() != b.specialState.index() ||
        std::tie(a.userID, a.online, a.isEnd, a.energy, a.attackTimes, a.nextEnergyPenalty) !=
        std::tie(b.userID, b.online, b.isEnd, b.energy, b.attackTimes, b.nextEnergyPenalty)) {
        return false;
    }
    if (auto* silent = std::get_if<SilentSpecial>(&a.specialState)) {
        return silent->infiniteBlade == std::get<SilentSpecial>(b.specialState).infiniteBlade;
    }
    if (auto* mage = std::get_if<MageSpecial>(&a.specialState)) {
        const auto& other = std::get<MageSpecial>(b.specialState);
        return mage->marks == other.marks && mage->staticDischarge == other.staticDischarge;
    }
    if (auto* watcher = std::get_if<WatcherSpecial>(&a.specialState)) {
        const auto& other = std::get<WatcherSpecial>(b.specialState);
        return watcher->status == other.status && watcher->statusChangeTime == other.statusChangeTime;
    }
    return true;
}

bool sameEnemy(const EnemyState& a, const EnemyState& b) {
    return sameCharacter(a, b) && a.enraged == b.enraged &&
           a.targetIndex == b.targetIndex && a.effects == b.effects;
}

bool sameCard(const CardState& a, const CardState& b) {
    return std::tie(a.id, a.name, a.asset, a.description, a.cost, a.type, a.exhaust) ==
           std::tie(b.id, b.name, b.asset, b.description, b.cost, b.type, b.exhaust);
}

bool sameBattle(const BattleState& a, const BattleState& b) {
    return std::tie(a.round, a.localPlayerIndex, a.paused, a.result,
                    a.drawPileSize, a.discardPileSize, a.pendingDiscardCount) ==
           std::tie(b.round, b.localPlayerIndex, b.paused, b.result,
                    b.drawPileSize, b.discardPileSize, b.pendingDiscardCount) &&
           std::equal(a.players.begin(), a.players.end(), b.players.begin(), b.players.end(), samePlayer) &&
           std::equal(a.enemies.begin(), a.enemies.end(), b.enemies.begin(), b.enemies.end(), sameEnemy) &&
           std::equal(a.hand.begin(), a.hand.end(), b.hand.begin(), b.hand.end(), sameCard);
}
} // namespace

RemoteBattleViewModel::RemoteBattleViewModel(NetworkClient& networkClient) : networkClient(networkClient) {
}

BattleState RemoteBattleViewModel::getBattleState() const {
    return state;
}

bool RemoteBattleViewModel::playCard(int cardIndex, int targetIndex) {
    nlohmann::json message = {
        {"cmd", "play_card"},
        {"data", {{"card_index", cardIndex}, {"target_index", targetIndex}}}
    };
    if (pending) {
        return false;
    }
    pending = networkClient.send(message.dump());
    return pending;
}

bool RemoteBattleViewModel::discardCard(int cardIndex) {
    nlohmann::json message = {
        {"cmd", "discard_card"},
        {"data", {{"card_index", cardIndex}}}
    };
    if (pending) {
        return false;
    }
    pending = networkClient.send(message.dump());
    return pending;
}

bool RemoteBattleViewModel::endTurn() {
    nlohmann::json message = {
        {"cmd", "end_turn"},
        {"data", nlohmann::json::object()}
    };
    if (pending) {
        return false;
    }
    pending = networkClient.send(message.dump());
    return pending;
}

// 由 RemoteGameSession 在整批消息处理完毕后统一通知。
bool RemoteBattleViewModel::updateState(BattleState newState) {
    if (sameBattle(state, newState)) {
        return false;
    }
    state = std::move(newState);
    return true;
}

bool RemoteBattleViewModel::isPending() const {
    return pending;
}

bool RemoteBattleViewModel::clearPending() {
    return std::exchange(pending, false);
}
} // namespace game::client
