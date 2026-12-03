// EventsEffects.cpp

#include <vector>

#include "effect/EffectFunctions.h"
#include "entity/Character.h"
#include "entity/Player.h"

namespace game::core::effect {
// REVIEW: 为 target 中的所有存活玩家随机获取 value 个遗物。
// 使用 dynamic_cast<Player*>() 获取玩家对象，
// 转换成功后调用 randomRelics(value)。
void random_relic(Character&, const std::vector<Character*>& target, int value) {
    for (Character* character : target) {
        if (!character->isAlive()) {
            continue;
        }
        Player* player = dynamic_cast<Player*>(character);
        if (player != nullptr) {
            player->randomRelics(value);
        }
    }
}

// REVIEW: 从 target 中所有存活玩家的永久牌组中移除 value 张卡牌。
// 使用 dynamic_cast<Player*>() 获取玩家对象，
// 转换成功后调用 removeCards(value)。
void remove_cards(Character&, const std::vector<Character*>& target, int value) {
    for (Character* character : target) {
        if (!character->isAlive()) {
            continue;
        }
        Player* player = dynamic_cast<Player*>(character);
        if (player != nullptr) {
            player->removeCards(value);
        }
    }
}

// 为 target 中的所有存活角色恢复最大生命值 value% 的生命值。
// 遍历 target，计算 getMaxHP() * value / 100，
// 调用 applyHeal() 完成治疗。
void heal_proportion(Character&, const std::vector<Character*>& target, int value) {
    for (Character* character : target) {
        if (!character->isAlive()) {
            continue;
        }
        int healAmount = character->getMaxHP() * value / 100;
        character->applyHeal(healAmount);
    }
}

// REVIEW: 随机升级 target 中所有存活玩家永久牌组中的 value 张卡牌。
// 使用 dynamic_cast<Player*>() 获取玩家对象，
// 转换成功后调用 upgradeRandomCards(value)。
void upgrade_random_card(Character&, const std::vector<Character*>& target, int value) {
    for (Character* character : target) {
        if (!character->isAlive()) {
            continue;
        }
        Player* player = dynamic_cast<Player*>(character);
        if (player != nullptr) {
            player->upgradeRandomCards(value);
        }
    }
}

// 为 target 中的所有存活角色增加 value 点最大生命值。
// 遍历 target，跳过死亡角色，调用 applyMaxHP(value)。
void add_max_hp(Character&, const std::vector<Character*>& target, int value) {
    for (Character* character : target) {
        if (!character->isAlive()) {
            continue;
        }
        character->applyMaxHP(value);
    }
}

// REVIEW: 为 target 中的所有存活玩家随机获取 value 张卡牌。
// 使用 dynamic_cast<Player*>() 获取玩家对象，
// 转换成功后调用 randomCards(value)。
void random_cards(Character&, const std::vector<Character*>& target, int value) {
    for (Character* character : target) {
        if (!character->isAlive()) {
            continue;
        }
        Player* player = dynamic_cast<Player*>(character);
        if (player != nullptr) {
            player->randomCards(value);
        }
    }
}

// REVIEW: 令 target 中的所有存活玩家选择并升级 value 张卡牌。
// 使用 dynamic_cast<Player*>() 获取玩家对象，
// 转换成功后调用 upgradeSelectedCards(value)。
void upgrade_selected_card(Character&, const std::vector<Character*>& target, int value) {
    for (Character* character : target) {
        if (!character->isAlive()) {
            continue;
        }
        Player* player = dynamic_cast<Player*>(character);
        if (player != nullptr) {
            player->upgradeSelectedCards(value);
        }
    }
}

} // namespace game::core::effect