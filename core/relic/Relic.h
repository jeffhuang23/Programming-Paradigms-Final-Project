// Relic.h

#ifndef RELIC
#define RELIC
#include <string>
#include <vector>

#include "effect/Effect.h"
#include "data/RelicDefinition.h"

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
};
} // namespace game::core
#endif