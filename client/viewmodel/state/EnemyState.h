// EnemyState.h

#ifndef ENEMY_STATE_H
#define ENEMY_STATE_H

#include <sstream>
#include <string>
#include <utility>
#include <vector>

#include "CharacterState.h"
#include "effect/EffectType.h"
#include "enemy/Enemy.h"

namespace game::client {
struct EnemyState : public CharacterState {
    bool enraged = false;
    int targetIndex = -1;
    std::vector<std::pair<core::EffectType, std::string>> effects;

    EnemyState(const core::Enemy& enemy)
        : CharacterState(enemy),
          enraged(enemy.isEnraged()) {
        for (const auto& effect : enemy.getCurrentAction()) {
            std::ostringstream effectDescription;
            switch (effect.getType()) {
            case game::core::EffectType::DAMAGE:
                effectDescription << "伤害";
                break;
            case game::core::EffectType::BLOCK:
                effectDescription << "护盾";
                break;
            case game::core::EffectType::HEAL:
                effectDescription << "治疗";
                break;
            case game::core::EffectType::STRENGTH:
                effectDescription << "力量";
                break;
            case game::core::EffectType::WEAK:
                effectDescription << "虚弱";
                break;
            case game::core::EffectType::VULNERABLE:
                effectDescription << "易伤";
                break;
            case game::core::EffectType::POISON:
                effectDescription << "中毒";
                break;
            case game::core::EffectType::REDUCE_ENERGY:
                effectDescription << "减少能量";
                break;
            default:
                effectDescription << "Effect(" << static_cast<int>(effect.getType()) << ")";
                break;
            }
            effectDescription << " " << effect.getValue();
            if (effect.getRepeat() == core::RepeatType::TRIPLE) {
                effectDescription << " x3";
            }
            effects.push_back(std::make_pair(effect.getType(), effectDescription.str()));
        }
    }

    EnemyState() = default;
};
} // namespace game::client

#endif // ENEMY_STATE_H
