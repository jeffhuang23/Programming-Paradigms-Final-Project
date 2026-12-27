// EffectReg.h

#ifndef EFFECT_REG_H
#define EFFECT_REG_H

#include <functional>
#include <vector>

#include "effect/EffectType.h"
#include "entity/Character.h"

namespace game::core {
namespace effect {
const std::function<void(Character&, const std::vector<Character*>&, int)>& getHandler(EffectType type);
}
} // namespace game::core

#endif // EFFECT_REG_H
