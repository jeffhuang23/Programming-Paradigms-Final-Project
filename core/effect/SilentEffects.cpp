// SilentEffects.cpp

#include <vector>

#include "effect/EffectFunctions.h"
#include "entity/Character.h"

namespace game::core::effect {
// TODO: 为 target 中的静默猎手增加无限刀刃效果。
// 使用 dynamic_cast<Silent*>() 获取静默猎手对象，
// 转换成功且角色存活时，调用 applyInfiniteBlades(value)。
void infinite_blades(Character&, const std::vector<Character*>& target, int value){

}
}