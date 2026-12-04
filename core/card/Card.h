// Card.h

#ifndef CARD
#define CARD

#include <string>
#include <optional>
#include <vector>

#include "effect/Effect.h"
#include "data/CardDefinition.h"

namespace game::core {
enum class CardType {
    ATTACK,
    SKILL
};

enum class CostType {
    FIXED,
    ALL_ENERGY
};

class CardUpgrade {
    int effectIndex = 0;
    int valueDelta = 0;
    std::string upgradeDescription;
    friend class CardInstance;
};

class CardInstance {
private:
    int id = 0;
    std::string name;
    int cost;
    CostType costType;
    CardType cardType;
    std::string description;
    std::string asset;
    bool exhaust = false;
    std::vector<Effect> effects;
    std::optional<CardUpgrade> upgrade;
    bool upgraded = false;

public:
    CardInstance(const CardDefinition& definition);
    bool canUpgrade() const;
    void cardUpgrade();
    int getCost() const;
    CostType getCostType() const;
    CardType getCardType() const;
    const std::vector<Effect>& getEffects() const;
    bool shouldExhaust() const;
    int getId() const;
    const std::string& getName() const;
    const std::string& getDescription() const;
    const std::string& getAsset() const;
    bool isUpgraded() const;
};
} // namespace game::core

#endif