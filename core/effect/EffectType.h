// EffectType.h

#ifndef EFFECT_TYPE_H
#define EFFECT_TYPE_H

namespace game::core {
enum class EffectType {
    // 通用角色效果
    DAMAGE,
    BLOCK,
    HEAL,
    STRENGTH,
    POISON,
    WEAK,
    VULNERABLE,
    MULTIPLY_POISON,
    CONSUME_POISON_DAMAGE,
    // 玩家效果
    ENERGY,
    REDUCE_ENERGY,
    DRAW,
    DISCARD,
    GET_CARD,
    ROTATE_DAMAGE,
    // 静默猎手专属
    INFINITE_BLADES,
    // 魔法师专属
    GENERATE_LIGHTNING,
    GENERATE_FROST,
    EVOKE_MARK,
    STATIC_DISCHARGE,
    TRIGGER_ALL_MARKS,
    // 观者专属
    ANGRY_MOOD,
    CALM_MOOD,
    MIND_CASTLE,
    IF_ANGRY_MOOD_DAMAGE,
    OTHER_MOOD_DAMAGE,
    // 联机怪物效果
    ALL_POISON,
    // 事件效果
    RANDOM_RELIC,
    REMOVE_CARDS,
    HEAL_PROPORTION,
    UPGRADE_RANDOM_CARD,
    ADD_MAX_HP,
    RANDOM_CARDS,
    UPGRADE_SELECTED_CARD,
};

enum class RepeatType {
    SINGLE_TIME, // 执行一次
    ENERGY_COST, // 能量消耗数为执行次数
    TRIPLE,      // 执行三次
    MARK_COUNT,  // 每个元素印记对应一个执行
};

enum class TargetType {
    SELF,
    SINGLE_OPPONENT,
    ALL_OPPONENTS,
    RANDOM_OPPONENT
};
} // namespace game::core

#endif // EFFECT_TYPE_H
