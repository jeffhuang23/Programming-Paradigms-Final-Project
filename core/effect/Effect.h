// Effect.h

#ifndef EFFECT
#define EFFECT

#include <functional>
#include <vector>

#include "entity/Character.h"
#include "effect/EffectType.h"

namespace game::core {
class Effect{
private:
    EffectType type;
    int value;
    std::function<void(Character&, const std::vector<Character*>&, int)> handler;
    RepeatType repeat;
    TargetType targets;

};

} // namespace game::core

#endif