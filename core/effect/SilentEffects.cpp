// SilentEffects.cpp

#include <vector>

#include "effect/EffectFunctions.h"
#include "entity/Character.h"
#include "player/Silent.h"

namespace game::core::effect {
// 为 target 中的静默猎手增加无限刀刃效果。
// 使用 dynamic_cast<Silent*>() 获取静默猎手对象，
// 转换成功且角色存活时，调用 applyInfiniteBlade(value)。
void infinite_blades(Character&, const std::vector<Character*>& target, int value) {
    for (Character* character : target) {
        Silent* silent = dynamic_cast<Silent*>(character);
        if (silent != nullptr && silent->isAlive()) {
            silent->applyInfiniteBlade(value);
        }
    }
}
} // namespace game::core::effect
