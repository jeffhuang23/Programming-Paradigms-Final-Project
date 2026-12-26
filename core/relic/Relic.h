// Relic.h

#ifndef RELIC_H
#define RELIC_H

#include <string>
#include <vector>

#include "data/RelicDefinition.h"
#include "effect/Effect.h"

namespace game::core {
enum class RelicTrigger {
    BATTLE_WIN,
    BATTLE_START,
    THIRD_ATTACK,
    TURN_END_WITHOUT_ATTACK
};

struct RelicEffect {
    RelicTrigger trigger;
    Effect effect;
};

class RelicInstance {
private:
    int id;
    std::string name;
    std::string description;
    std::string asset;
    std::vector<RelicEffect> effects;

public:
    RelicInstance(const RelicDefinition& definition);
    const std::vector<RelicEffect>& getEffects() const;
    int getId() const;
    const std::string& getName() const;
    const std::string& getDescription() const;
    const std::string& getAsset() const;
};
} // namespace game::core

#endif // RELIC_H
