// EffectReg.cpp

#include <functional>
#include <unordered_map>
#include <vector>

#include "effect/EffectFunctions.h"
#include "effect/EffectReg.h"
#include "effect/EffectType.h"

namespace game::core::effect {
static const std::unordered_map<EffectType, std::function<void(Character&, const std::vector<Character*>&, int)>> effectTable = {
    {EffectType::DAMAGE, damage}, // 继续往后把34个函数填充完成，其中ALL_POISON也对应poison函数
    {EffectType::BLOCK, block},
    {EffectType::HEAL, heal},
    {EffectType::STRENGTH, strength},
    {EffectType::POISON, poison},
    {EffectType::ALL_POISON, poison},
    {EffectType::WEAK, weak},
    {EffectType::VULNERABLE, vulnerable},
    {EffectType::MULTIPLY_POISON, multiply_poison},
    {EffectType::CONSUME_POISON_DAMAGE, consume_poison_damage},
    {EffectType::ENERGY, energy},
    {EffectType::REDUCE_ENERGY, reduce_energy},
    {EffectType::DRAW, draw},
    {EffectType::DISCARD, discard},
    {EffectType::GET_CARD, get_card},
    {EffectType::ROTATE_DAMAGE, rotate_damage},
    {EffectType::INFINITE_BLADES, infinite_blades},
    {EffectType::GENERATE_LIGHTNING, generate_lightning},
    {EffectType::GENERATE_FROST, generate_frost},
    {EffectType::EVOKE_MARK, evoke_mark},
    {EffectType::STATIC_DISCHARGE, static_discharge},
    {EffectType::TRIGGER_ALL_MARKS, trigger_all_marks},
    {EffectType::ANGRY_MOOD, angry_mood},
    {EffectType::CALM_MOOD, calm_mood},
    {EffectType::MIND_CASTLE, mind_castle},
    {EffectType::IF_ANGRY_MOOD_DAMAGE, if_angry_mood_damage},
    {EffectType::OTHER_MOOD_DAMAGE, other_mood_damage},
    {EffectType::RANDOM_RELIC, random_relic},
    {EffectType::REMOVE_CARDS, remove_cards},
    {EffectType::HEAL_PROPORTION, heal_proportion},
    {EffectType::UPGRADE_RANDOM_CARD, upgrade_random_card},
    {EffectType::ADD_MAX_HP, add_max_hp},
    {EffectType::RANDOM_CARDS, random_cards},
    {EffectType::UPGRADE_SELECTED_CARD, upgrade_selected_card}
};

// 使用unorder_map.at()根据type找相应函数
const std::function<void(Character&, const std::vector<Character*>&, int)>& getHandler(EffectType type) {
    return effectTable.at(type);
}
} // namespace game::core::effect
