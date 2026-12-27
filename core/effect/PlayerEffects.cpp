// PlayerEffects.cpp

#include <vector>

#include "effect/EffectFunctions.h"
#include "entity/Character.h"
#include "entity/Player.h"

namespace game::core::effect {
// 为 target 中的所有存活玩家增加 value 点当前能量。
// 使用 dynamic_cast<Player*>() 获取玩家对象，
// 转换成功后调用 applyEnergy(value)。
void energy(Character&, const std::vector<Character*>& target, int value) {
    for (Character* character : target) {
        if (!character->isAlive()) {
            continue;
        }
        Player* player = dynamic_cast<Player*>(character);
        if (player != nullptr) {
            player->applyEnergy(value);
        }
    }
}

// 为 target 中的所有存活玩家增加 value 点下回合能量惩罚。
// 使用 dynamic_cast<Player*>() 获取玩家对象，
// 转换成功后调用 applyEnergyPenalty(value)。
void reduce_energy(Character&, const std::vector<Character*>& target, int value) {
    for (Character* character : target) {
        if (!character->isAlive()) {
            continue;
        }
        Player* player = dynamic_cast<Player*>(character);
        if (player != nullptr) {
            player->applyEnergyPenalty(value);
        }
    }
}

// 为 target 中的所有存活玩家抽取 value 张卡牌。
// 使用 dynamic_cast<Player*>() 获取玩家对象，
// 转换成功后调用 drawCards(value)。
void draw(Character&, const std::vector<Character*>& target, int value) {
    for (Character* character : target) {
        if (!character->isAlive()) {
            continue;
        }
        Player* player = dynamic_cast<Player*>(character);
        if (player != nullptr) {
            player->drawCards(value);
        }
    }
}

// 令 target 中的所有存活玩家弃置 value 张手牌。
// 使用 dynamic_cast<Player*>() 获取玩家对象，
// 转换成功后调用 discardCards(value)。
void discard(Character&, const std::vector<Character*>& target, int value) {
    for (Character* character : target) {
        if (!character->isAlive()) {
            continue;
        }
        Player* player = dynamic_cast<Player*>(character);
        if (player != nullptr) {
            player->discardCards(value);
        }
    }
}

// 为 target 中的所有存活玩家生成一张 ID 为 value 的卡牌。
// 使用 dynamic_cast<Player*>() 获取玩家对象，
// 转换成功后调用 getCard(value)。
void get_card(Character&, const std::vector<Character*>& target, int value) {
    for (Character* character : target) {
        if (!character->isAlive()) {
            continue;
        }
        Player* player = dynamic_cast<Player*>(character);
        if (player != nullptr) {
            player->getCard(value);
        }
    }
}

} // namespace game::core::effect
