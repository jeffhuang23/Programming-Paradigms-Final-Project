// RemoteBattleViewModel.cpp

#include "viewmodel/RemoteBattleViewModel.h"
#include "network/NetworkClient.h"

#include <nlohmann/json.hpp>
namespace game::client {
RemoteBattleViewModel::RemoteBattleViewModel(NetworkClient& networkClient): networkClient(networkClient){

}

BattleState RemoteBattleViewModel::getBattleState() const{
    return state;
}

bool RemoteBattleViewModel::playCard(int cardIndex, int targetIndex){
    nlohmann::json message = {
        {"cmd", "play_card"},
        {"data", {
            {"card_index", cardIndex},
            {"target_index", targetIndex}
        }}
    };
    return networkClient.send(message.dump());
}

bool RemoteBattleViewModel::discardCard(int cardIndex){
    nlohmann::json message = {
        {"cmd", "discard_card"},
        {"data", {
            {"card_index", cardIndex}
        }}
    };
    return networkClient.send(message.dump());
}

bool RemoteBattleViewModel::endTurn(){
    nlohmann::json message = {
        {"cmd", "end_turn"},
        {"data", nlohmann::json::object()}
    };
    return networkClient.send(message.dump());
}

void RemoteBattleViewModel::updateState(BattleState newState){
    state = std::move(newState);
    notifyChange();
}
}