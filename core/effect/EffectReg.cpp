// EffectReg.cpp

#include<functional>
#include<vector>
#include<unordered_map>

#include "effect/EffectReg.h"
#include "effect/EffectFunctions.h"
#include "effect/EffectType.h"

namespace game::core::effect {
static const std::unordered_map<EffectType,  std::function<void(Character&, const std::vector<Character*>&, int)>> effectTable = {
    {EffectType::DAMAGE, damage} // TODO：继续往后把34个函数填充完成，其中ALL_POISON也对应poison函数
};

// 使用unorder_map.at()根据type找相应函数
const std::function<void(Character&, const std::vector<Character*>&, int)>& getHandler(EffectType type){
    return effectTable.at(type);
}
}