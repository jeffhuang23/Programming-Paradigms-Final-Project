// StateParser.cpp

#include <stdexcept>
#include <string>
#include <utility>

#include <nlohmann/json.hpp>

#include "viewmodel/state/StateParser.h"

namespace game::client {

void deserializeCharacter(
    CharacterState& state,
    const nlohmann::json& data
) {
    state.id = data.at("id").get<int>();
    state.name = data.at("name").get<std::string>();
    state.asset = data.at("asset").get<std::string>();
    state.currentHP = data.at("current_hp").get<int>();
    state.maxHP = data.at("max_hp").get<int>();
    state.block = data.at("block").get<int>();
    state.strength = data.at("strength").get<int>();
    state.weak = data.at("weak").get<int>();
    state.vulnerable = data.at("vulnerable").get<int>();
    state.poison = data.at("poison").get<int>();
    state.alive = data.at("alive").get<bool>();
}

CardState deserializeCard(const nlohmann::json& data) {
    CardState state;
    state.id = data.at("id").get<int>();
    state.name = data.at("name").get<std::string>();
    state.asset = data.at("asset").get<std::string>();
    state.description = data.at("description").get<std::string>();
    state.cost = data.at("cost").get<std::string>();
    state.type = static_cast<core::CardType>(data.at("type").get<int>());
    state.exhaust = data.at("exhaust").get<bool>();
    return state;
}

PlayerState deserializePlayer(const nlohmann::json& data) {
    PlayerState state;
    deserializeCharacter(state, data);
    state.userID = data.at("user_id").get<int>();
    state.online = data.at("online").get<bool>();
    state.isEnd = data.at("is_end").get<bool>();
    state.energy = data.at("energy").get<int>();
    state.attackTimes = data.at("attack_times").get<int>();
    state.nextEnergyPenalty = data.at("next_energy_penalty").get<int>();
    const auto& special = data.at("special_state");
    switch (state.id) {
    case 1:
        state.specialState = IroncladSpecial();
        break;
    case 2:
        state.specialState = SilentSpecial{
            special.at("infinite_blade").get<int>()
        };
        break;
    case 3: {
        MageSpecial mage;
        for (const auto& mark : special.at("marks")) {
            mage.marks.push_back(
                static_cast<core::MarkType>(mark.get<int>())
            );
        }
        mage.staticDischarge = special.at("static_discharge").get<int>();
        state.specialState = std::move(mage);
        break;
    }
    case 4:
        state.specialState = WatcherSpecial{
            static_cast<core::WatcherStatus>(
                special.at("status").get<int>()
            ),
            special.at("status_change_time").get<int>()
        };
        break;
    default:
        throw std::invalid_argument("Unknown character ID");
    }
    return state;
}

EnemyState deserializeEnemy(const nlohmann::json& data) {
    EnemyState state;
    deserializeCharacter(state, data);
    state.enraged = data.at("enraged").get<bool>();
    state.targetIndex = data.at("target_index").get<int>();
    for (const auto& effect : data.at("effects")) {
        state.effects.emplace_back(
            static_cast<core::EffectType>(effect.at(0).get<int>()),
            effect.at(1).get<std::string>()
        );
    }
    return state;
}

BattleState deserializeBattle(
    const nlohmann::json& data,
    int userID
) {
    BattleState state;
    state.round = data.at("round").get<int>();
    state.localPlayerIndex = -1;
    const auto result = data.at("result").get<std::string>();
    if (result == "WIN") {
        state.result = core::BattleResult::WIN;
    }
    else if (result == "LOSE") {
        state.result = core::BattleResult::LOSE;
    }
    else if (result == "ONGOING") {
        state.result = core::BattleResult::ONGOING;
    }
    else {
        throw std::invalid_argument("Unknown battle result");
    }
    for (const auto& player : data.at("players")) {
        state.players.push_back(deserializePlayer(player));
        if (player.at("user_id").get<int>() == userID) {
            state.localPlayerIndex =
                static_cast<int>(state.players.size()) - 1;
            for (const auto& card : player.at("hand")) {
                state.hand.push_back(deserializeCard(card));
            }
            state.drawPileSize =
                player.at("draw_pile_size").get<int>();
            state.discardPileSize =
                player.at("discard_pile_size").get<int>();
            state.pendingDiscardCount =
                player.at("pending_discard_count").get<int>();
        }
    }
    for (const auto& enemy : data.at("enemies")) {
        state.enemies.push_back(deserializeEnemy(enemy));
    }
    if (state.localPlayerIndex == -1) {
        throw std::invalid_argument("Local player not found");
    }
    return state;
}

} // namespace game::client
