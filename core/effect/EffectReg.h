// EffectReg.h

#ifndef EFFECT_REG
#define EFFECT_REG

#include <functional>
#include <vector>

#include "entity/Character.h"
#include "effect/EffectType.h"

namespace game::core {
namespace effect {
const std::function<void(Character&, const std::vector<Character*>&, int)>& getHandler(EffectType type);
}
} // namespace game::core
#endif