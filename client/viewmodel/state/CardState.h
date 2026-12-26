// CardState.h

#ifndef CARD_STATE_H
#define CARD_STATE_H

#include <string>

#include "card/Card.h"

namespace game::client {
struct CardState {
    int id = 0;
    std::string name;
    std::string asset;
    std::string description;
    std::string cost;
    core::CardType type = core::CardType::ATTACK;
    bool exhaust = false;

    CardState(const core::CardInstance& card)
        : id(card.getId()),
          name(card.getName() + (card.isUpgraded() ? "+" : "")),
          asset(card.getAsset()),
          description(card.getDescription()),
          cost(card.getCostType() == core::CostType::ALL_ENERGY ? "X" : std::to_string(card.getCost())),
          type(card.getCardType()),
          exhaust(card.shouldExhaust()) {
    }

    CardState() = default;
};
} // namespace game::client

#endif // CARD_STATE_H
