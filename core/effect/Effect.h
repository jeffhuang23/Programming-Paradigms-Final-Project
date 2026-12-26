// Effect.h

#ifndef EFFECT_H
#define EFFECT_H

#include <functional>
#include <vector>

#include "data/CardDefinition.h"
#include "data/EnemyDefinition.h"
#include "data/EventDefinition.h"
#include "data/RelicDefinition.h"
#include "effect/EffectType.h"
#include "entity/Character.h"

namespace game::core {
class Effect {
private:
    EffectType type;
    int value;
    std::function<void(Character&, const std::vector<Character*>&, int)> handler;
    RepeatType repeat;
    TargetType targets;
    Effect(EffectType type, int value, RepeatType repeat, TargetType targets);

public:
    Effect(const CardEffectDefinition& definition);
    Effect(const RelicEffectDefinition& definition);
    Effect(const EnemyEffectDefinition& definition);
    Effect(const EventOptionEffectDefinition& definition);
    void addValue(int value);
    void execute(Character& source, const std::vector<Character*>& targets) const;
    EffectType getType() const;
    TargetType getTargets() const;
    RepeatType getRepeat() const;
    int getValue() const;
};

} // namespace game::core

#endif // EFFECT_H
