// RemoteBattleViewModel.cpp

#include "viewmodel/RemoteBattleViewModel.h"
#include "network/NetworkClient.h"

#include <nlohmann/json.hpp>
namespace game::client {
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

void RemoteBattleViewModel::updateState(BattleState newState) {
    state = std::move(newState);
    notifyChange();
}

bool RemoteBattleViewModel::isPending() const{
    return pending;
}

void RemoteBattleViewModel::clearPending(){
    pending = false;
    notifyChange();
}
} // namespace game::client