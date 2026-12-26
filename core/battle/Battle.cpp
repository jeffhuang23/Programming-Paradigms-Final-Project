// Battle.cpp

// playCard()、executeEffect()、enemyTurn()、endTurn() 及 finishBattle() 结算边界逻辑由 Antigravity (Gemini) 辅助生成，经人工审核及 25 局回放与 46 项边界测试验证无误后使用（详见 docs/ai-records/009-dev-chat-transcript.md）

#include <cstddef>
#include <random>
#include <utility>

#include "battle/Battle.h"
#include "effect/EffectFunctions.h"
#include "entity/Player.h"
#include "player/Mage.h"
#include "relic/Relic.h"
#include "utils/Logger.h"
#include "utils/Random.h"

namespace game::core {
// 初始化玩家列表、敌人列表及回合标记。
// 玩家对象由上层持有，战斗期间不得销毁或移动；敌人由 Battle 持有。
Battle::Battle(const std::vector<Player*>& players, const std::vector<Enemy>& enemies)
    : players(players), enemies(enemies), playerIsEnd(players.size(), false),
      enemyTargetIndices(enemies.size(), -1) {
}

// 初始化新回合。
// 1. 将 round 增加1，重置所有玩家的回合结束标记。
// 2. 调用所有存活玩家的 roundBegin()。
// 3. 将 enemyTargetIndices 全部重置为 -1，调用 refreshEnemyTargets() 锁定本回合目标。
// 敌人的行动内容由 getCurrentAction() 提供，无需额外存储副本。
void Battle::roundBegin() {
    ++round;
    logger::log->info("[Battle] Round {} started", round);
    for (std::size_t i = 0; i < playerIsEnd.size(); ++i) {
        playerIsEnd[i] = false;
    }
    for (Player* player : players) {
        if (player->isAlive()) {
            player->roundBegin();
        }
    }
    for (std::size_t i = 0; i < enemyTargetIndices.size(); ++i) {
        enemyTargetIndices[i] = -1;
    }
    refreshEnemyTargets();
}

// 更新敌人锁定的目标。
// 1. 获取所有存活玩家的下标。
// 2. 遍历敌人，若敌人死亡或无存活玩家，将对应目标设为 -1。
// 3. 若当前锁定目标仍然存活，保留原目标；否则使用 random::engine 随机选择一个存活玩家。
// enemyTargetIndices 与 enemies 一一对应，不重新生成敌人的行动内容。
void Battle::refreshEnemyTargets() {
    std::vector<int> alivePlayerIndices;
    for (std::size_t i = 0; i < players.size(); ++i) {
        if (players[i]->isAlive()) {
            alivePlayerIndices.push_back(static_cast<int>(i));
        }
    }
    for (std::size_t i = 0; i < enemies.size(); ++i) {
        if (!enemies[i].isAlive() || alivePlayerIndices.empty()) {
            enemyTargetIndices[i] = -1;
            continue;
        }
        int currentTarget = enemyTargetIndices[i];
        if (currentTarget >= 0 &&
            static_cast<std::size_t>(currentTarget) < players.size() &&
            players[currentTarget]->isAlive()) {
            continue;
        }
        std::uniform_int_distribution<std::size_t> dist(0, alivePlayerIndices.size() - 1);
        enemyTargetIndices[i] = alivePlayerIndices[dist(random::engine)];
    }
}

// 开始战斗，用于完成战斗前的准备。
// 1. 若 round != 0 或 result != ONGOING，拒绝重复开始。
// 2. 初始化所有玩家的战斗状态并检查胜负，若结束则 finishBattle() 后返回。
// 3. 调用 roundBegin()。
// 4. 按顺序触发所有存活玩家的 BATTLE_START 类遗物，仅第一回合触发。
// 5. 检查胜负，若结束则 finishBattle() 后返回；否则刷新敌人目标。
void Battle::startBattle() {
    if (round != 0 || result != BattleResult::ONGOING) {
        return;
    }
    for (Player* player : players) {
        player->initialBattle();
    }
    logger::log->info("[Battle] Battle started: players={}, enemies={}", players.size(), enemies.size());
    if (checkBattleResult() != BattleResult::ONGOING) {
        finishBattle();
        return;
    }
    roundBegin();
    for (Player* player : players) {
        if (player->isAlive()) {
            triggerRelics(*player, RelicTrigger::BATTLE_START);
        }
        if (result != BattleResult::ONGOING) {
            break;
        }
    }
    if (checkBattleResult() != BattleResult::ONGOING) {
        finishBattle();
        return;
    }
    refreshEnemyTargets();
}

// 触发指定玩家在对应时机生效的遗物。
// 1. 按装备顺序遍历玩家持有的遗物。
// 2. 遍历遗物的效果列表，筛选 trigger 匹配的效果。
// 3. 执行对应效果，普通遗物调用 executeEffect()，若战斗结束则停止后续普通遗物。
// THIRD_ATTACK 仅在每回合第三张攻击牌时触发一次，由 playCard() 判断。
// 若本次为群体攻击、没有单体目标或原目标已死亡，则随机选择一个存活敌人；无存活敌人则跳过。
// BATTLE_WIN 仅由 finishBattle() 触发；当前仅有 SELF 类治疗效果，直接调用 effect.execute(player, {&player})，
// 不受战斗已结束的限制，也不重新判定胜负。
void Battle::triggerRelics(Player& player, RelicTrigger trigger, int targetIndex) {
    for (const RelicInstance& relic : player.getRelics()) {
        for (const RelicEffect& relicEffect : relic.getEffects()) {
            if (relicEffect.trigger != trigger) {
                continue;
            }
            if (trigger == RelicTrigger::BATTLE_WIN) {
                logger::log->debug("[Battle] Relic {} triggered by {}: trigger={}, effect={}", relic.getId(), player.getId(), static_cast<int>(trigger), static_cast<int>(relicEffect.effect.getType()));
                relicEffect.effect.execute(player, {&player});
                continue;
            }
            if (result != BattleResult::ONGOING) {
                return;
            }
            int resolvedTarget = targetIndex;
            if (trigger == RelicTrigger::THIRD_ATTACK) {
                bool targetValid = resolvedTarget >= 0 &&
                                   static_cast<std::size_t>(resolvedTarget) < enemies.size() &&
                                   enemies[resolvedTarget].isAlive();
                if (!targetValid) {
                    std::vector<int> aliveEnemyIndices;
                    for (std::size_t i = 0; i < enemies.size(); ++i) {
                        if (enemies[i].isAlive()) {
                            aliveEnemyIndices.push_back(static_cast<int>(i));
                        }
                    }
                    if (aliveEnemyIndices.empty()) {
                        continue;
                    }
                    std::uniform_int_distribution<std::size_t> dist(0, aliveEnemyIndices.size() - 1);
                    resolvedTarget = aliveEnemyIndices[dist(random::engine)];
                }
            }
            logger::log->debug("[Battle] Relic {} triggered by {}: trigger={}, effect={}", relic.getId(), player.getId(), static_cast<int>(trigger), static_cast<int>(relicEffect.effect.getType()));
            executeEffect(player, relicEffect.effect, resolvedTarget);
            if (result != BattleResult::ONGOING) {
                return;
            }
        }
    }
}

// 执行指定效果。
// 1. 若战斗已结束或 source 已死亡，直接返回。根据 RepeatType 确定执行次数；MARK_COUNT 使用执行前的印记数量。
// 2. 每次执行前根据 TargetType 和 source 解析目标：SELF 为自身；对手为敌方存活角色；
//    SINGLE_OPPONENT 使用指定下标，若目标死亡则跳过，不自动改换；随机目标每次重新选择。
//    GENERATE_LIGHTNING、GENERATE_FROST、EVOKE_MARK、TRIGGER_ALL_MARKS 特殊处理：
//    即使定义为 SELF，也传入全部存活敌人，由印记效果自行决定随机目标及自身护盾。
// 3. 调用 effect.execute() 执行一次效果。
// 4. 调用 resolveReactions()，再调用 checkBattleResult()；若战斗结束或 source 死亡，停止后续重复执行。
// 5. 调用 refreshEnemyTargets() 维护存活目标；每次重复执行之间均需完成反应结算。
// 不在本函数调用 finishBattle()，由最外层公开操作统一结算。
void Battle::executeEffect(Character& source, const Effect& effect, int targetIndex, int energySpent) {
    if (result != BattleResult::ONGOING || !source.isAlive()) {
        return;
    }
    int repeatCount = 1;
    switch (effect.getRepeat()) {
    case RepeatType::SINGLE_TIME:
        repeatCount = 1;
        break;
    case RepeatType::TRIPLE:
        repeatCount = 3;
        break;
    case RepeatType::ENERGY_COST:
        repeatCount = energySpent;
        break;
    case RepeatType::MARK_COUNT: {
        Mage* mageSource = dynamic_cast<Mage*>(&source);
        repeatCount = (mageSource != nullptr) ? static_cast<int>(mageSource->getMarks().size()) : 0;
        break;
    }
    }

    EffectType effectType = effect.getType();
    bool isMarkEffect = effectType == EffectType::GENERATE_LIGHTNING ||
                        effectType == EffectType::GENERATE_FROST ||
                        effectType == EffectType::EVOKE_MARK ||
                        effectType == EffectType::TRIGGER_ALL_MARKS;
    bool sourceIsPlayer = dynamic_cast<Player*>(&source) != nullptr;

    for (int i = 0; i < repeatCount; ++i) {
        if (result != BattleResult::ONGOING || !source.isAlive()) {
            break;
        }
        std::vector<Character*> resolvedTargets;
        if (isMarkEffect) {
            for (Enemy& enemy : enemies) {
                if (enemy.isAlive()) {
                    resolvedTargets.push_back(&enemy);
                }
            }
        }
        else {
            switch (effect.getTargets()) {
            case TargetType::SELF:
                resolvedTargets.push_back(&source);
                break;
            case TargetType::SINGLE_OPPONENT: {
                if (sourceIsPlayer) {
                    if (targetIndex >= 0 &&
                        static_cast<std::size_t>(targetIndex) < enemies.size() &&
                        enemies[targetIndex].isAlive()) {
                        resolvedTargets.push_back(&enemies[targetIndex]);
                    }
                }
                else {
                    if (targetIndex >= 0 &&
                        static_cast<std::size_t>(targetIndex) < players.size() &&
                        players[targetIndex]->isAlive()) {
                        resolvedTargets.push_back(players[targetIndex]);
                    }
                }
                if (resolvedTargets.empty()) {
                    continue;
                }
                break;
            }
            case TargetType::ALL_OPPONENTS:
                if (sourceIsPlayer) {
                    for (Enemy& enemy : enemies) {
                        if (enemy.isAlive()) {
                            resolvedTargets.push_back(&enemy);
                        }
                    }
                }
                else {
                    for (Player* player : players) {
                        if (player->isAlive()) {
                            resolvedTargets.push_back(player);
                        }
                    }
                }
                break;
            case TargetType::RANDOM_OPPONENT: {
                std::vector<Character*> aliveOpponents;
                if (sourceIsPlayer) {
                    for (Enemy& enemy : enemies) {
                        if (enemy.isAlive()) {
                            aliveOpponents.push_back(&enemy);
                        }
                    }
                }
                else {
                    for (Player* player : players) {
                        if (player->isAlive()) {
                            aliveOpponents.push_back(player);
                        }
                    }
                }
                if (aliveOpponents.empty()) {
                    continue;
                }
                std::uniform_int_distribution<std::size_t> dist(0, aliveOpponents.size() - 1);
                resolvedTargets.push_back(aliveOpponents[dist(random::engine)]);
                break;
            }
            }
        }
        logger::log->debug("[Battle] Execute effect {}: source={}, value={}, targets={}, repeat={}/{}", static_cast<int>(effectType), source.getName(), effect.getValue(), resolvedTargets.size(), i + 1, repeatCount);
        effect.execute(source, resolvedTargets);
        resolveReactions();
        checkBattleResult();
        if (result != BattleResult::ONGOING || !source.isAlive()) {
            break;
        }
        refreshEnemyTargets();
    }
}

// 处理本次效果引发的静电释放，按玩家顺序结算。
// 1. 遍历玩家，使用 dynamic_cast<Mage*>() 获取魔法师对象。
// 2. 调用 consumePendingLightning() 获取并清零待生成的印记数量。
// 3. 若魔法师仍存活且数量大于0，收集当前全部存活敌人作为目标，
//    调用 effect::generate_lightning() 生成对应数量的闪电印记。
// 每名魔法师结算前重新收集存活敌人；死亡魔法师不触发反应。
void Battle::resolveReactions() {
    for (Player* player : players) {
        Mage* mage = dynamic_cast<Mage*>(player);
        if (mage == nullptr) {
            continue;
        }
        int pendingCount = mage->consumePendingLightning();
        if (!mage->isAlive() || pendingCount <= 0) {
            continue;
        }
        std::vector<Character*> aliveEnemies;
        for (Enemy& enemy : enemies) {
            if (enemy.isAlive()) {
                aliveEnemies.push_back(&enemy);
            }
        }
        logger::log->debug("[Battle] Static discharge: player={}, marks={}", mage->getId(), pendingCount);
        effect::generate_lightning(*mage, aliveEnemies, pendingCount);
    }
}

// 玩家打出卡牌。
// 1. 检查 round > 0、result == ONGOING、玩家下标合法、存活且未结束回合、手牌下标、能量及目标是否合法。
//    若存在待弃牌数量或其他检查失败，返回 false，不修改游戏状态。
// 2. 根据卡牌费用类型计算实际消耗的能量。
// 3. 扣除能量，并从手牌中取出当前卡牌（按值保存）。
// 4. 按顺序调用 executeEffect() 执行卡牌效果，每次检查胜负，若战斗结束则停止后续效果。
// 5. 若为攻击牌，增加攻击次数；仅当战斗仍在进行且次数恰好为3时触发 THIRD_ATTACK 遗物。
// 6. 将打出的卡牌移入弃牌堆，消耗类卡牌除外；即使战斗已经结束也完成本次出牌的牌堆结算。
// 7. 检查胜负，若结束则调用 finishBattle()；否则刷新敌人目标（狂暴后的行动从 Enemy 即时获取）。
// 8. 成功接受并执行本次操作返回 true，包括操作导致战斗结束的情况。
bool Battle::playCard(int playerIndex, int cardIndex, int targetIndex) {
    if (round <= 0 || result != BattleResult::ONGOING) {
        logger::log->info("[Battle] Player {} failed to play card {} targeting {}", playerIndex, cardIndex, targetIndex);
        return false;
    }
    if (playerIndex < 0 || static_cast<std::size_t>(playerIndex) >= players.size()) {
        logger::log->info("[Battle] Player {} failed to play card {} targeting {}", playerIndex, cardIndex, targetIndex);
        return false;
    }
    Player* player = players[playerIndex];
    if (!player->isAlive() || playerIsEnd[playerIndex] || player->getPendingDiscardCount() > 0) {
        logger::log->info("[Battle] Player {} failed to play card {} targeting {}", playerIndex, cardIndex, targetIndex);
        return false;
    }
    const std::vector<CardInstance>& hand = player->getHand();
    if (cardIndex < 0 || static_cast<std::size_t>(cardIndex) >= hand.size()) {
        logger::log->info("[Battle] Player {} failed to play card {} targeting {}", playerIndex, cardIndex, targetIndex);
        return false;
    }
    const CardInstance& cardRef = hand[cardIndex];
    if (cardRef.getCostType() == CostType::FIXED && player->getEnergy() < cardRef.getCost()) {
        logger::log->info("[Battle] Player {} failed to play card {} targeting {}", playerIndex, cardIndex, targetIndex);
        return false;
    }
    for (const Effect& effect : cardRef.getEffects()) {
        EffectType effectType = effect.getType();
        bool isMarkEffect = effectType == EffectType::GENERATE_LIGHTNING ||
                            effectType == EffectType::GENERATE_FROST ||
                            effectType == EffectType::EVOKE_MARK ||
                            effectType == EffectType::TRIGGER_ALL_MARKS;
        if (effectType == EffectType::EVOKE_MARK) {
            Mage* mage = dynamic_cast<Mage*>(player);
            if (mage != nullptr && mage->getMarks().empty()) {
                logger::log->info("[Battle] Player {} failed to play card {} targeting {}", playerIndex, cardIndex, targetIndex);
                return false;
            }
        }
        if (!isMarkEffect && effect.getTargets() == TargetType::SINGLE_OPPONENT) {
            if (targetIndex < 0 ||
                static_cast<std::size_t>(targetIndex) >= enemies.size() ||
                !enemies[targetIndex].isAlive()) {
                logger::log->info("[Battle] Player {} failed to play card {} targeting {}", playerIndex, cardIndex, targetIndex);
                return false;
            }
        }
    }

    int energySpent = (cardRef.getCostType() == CostType::ALL_ENERGY) ? player->getEnergy() : cardRef.getCost();
    player->consumeEnergy(energySpent);
    CardInstance playedCard = player->takeCard(cardIndex);
    logger::log->info("[Battle] Player {} played card {} (id={}, name={}) targeting {} in round {}, energy spent={}", playerIndex, cardIndex, playedCard.getId(), playedCard.getName(), targetIndex, round, energySpent);

    for (const Effect& effect : playedCard.getEffects()) {
        executeEffect(*player, effect, targetIndex, energySpent);
        if (checkBattleResult() != BattleResult::ONGOING) {
            break;
        }
    }

    if (playedCard.getCardType() == CardType::ATTACK) {
        player->addAttackTimes();
        if (result == BattleResult::ONGOING && player->getAttackTimes() == 3) {
            triggerRelics(*player, RelicTrigger::THIRD_ATTACK, targetIndex);
        }
    }

    if (!playedCard.shouldExhaust()) {
        player->discardPlayedCard(std::move(playedCard));
    }

    if (checkBattleResult() != BattleResult::ONGOING) {
        finishBattle();
    }
    else {
        refreshEnemyTargets();
    }
    return true;
}

// 执行玩家主动弃牌操作。
// 1. 检查 round > 0、result == ONGOING、玩家下标合法、玩家存活且未结束回合、手牌下标合法。
// 2. 检查该玩家的 getPendingDiscardCount() 是否大于0。
//    任一检查失败则返回 false，不修改游戏状态。
// 3. 调用 Player::discardCard(cardIndex)，成功返回 true。
// 仅限制需要弃牌的玩家，不影响其他玩家的操作。
bool Battle::discardCard(int playerIndex, int cardIndex) {
    if (round <= 0 || result != BattleResult::ONGOING) {
        logger::log->info("[Battle] Player {} failed to discard card {}", playerIndex, cardIndex);
        return false;
    }
    if (playerIndex < 0 || static_cast<std::size_t>(playerIndex) >= players.size()) {
        logger::log->info("[Battle] Player {} failed to discard card {}", playerIndex, cardIndex);
        return false;
    }
    Player* player = players[playerIndex];
    if (!player->isAlive() || playerIsEnd[playerIndex] || player->getPendingDiscardCount() <= 0) {
        logger::log->info("[Battle] Player {} failed to discard card {}", playerIndex, cardIndex);
        return false;
    }
    if (cardIndex < 0 || static_cast<std::size_t>(cardIndex) >= player->getHand().size()) {
        logger::log->info("[Battle] Player {} failed to discard card {}", playerIndex, cardIndex);
        return false;
    }
    player->discardCard(cardIndex);
    logger::log->info("[Battle] Player {} discarded card {}", playerIndex, cardIndex);
    return true;
}

// 结束指定玩家的当前回合。
// 1. 检查 round > 0、result == ONGOING、玩家下标合法、存活且未结束回合。
//    若尚未完成主动弃牌或其他检查失败，返回 false，不修改游戏状态。
// 2. 若为魔法师，调用 effect::trigger_all_marks()，传入全部存活敌人，value 为1。
// 3. 调用 decayStatus() 衰减虚弱和易伤。
// 4. 将该玩家的回合结束标记设为 true。
// 5. 判断战斗是否结束，若结束则调用 finishBattle() 并返回 true。
// 6. 若仍有存活玩家未结束回合，则直接返回 true。
// 7. 调用 enemyTurn()，若战斗结束则调用 finishBattle() 并返回 true。
// 8. 调用 roundEnd()，若战斗结束则调用 finishBattle() 并返回 true。
// 9. 调用 roundBegin()，准备下一回合，返回 true。
bool Battle::endTurn(int playerIndex) {
    if (result != BattleResult::ONGOING) {
        logger::log->info("[Battle] Player {} failed to end turn in round {}", playerIndex, round);
        return false;
    }
    Player* player = players[playerIndex];
    if (!player->isAlive() || playerIsEnd[playerIndex] || player->getPendingDiscardCount() > 0) {
        logger::log->info("[Battle] Player {} failed to end turn in round {}", playerIndex, round);
        return false;
    }
    Mage* mage = dynamic_cast<Mage*>(player);
    if (mage != nullptr) {
        std::vector<Character*> aliveEnemies;
        for (Enemy& enemy : enemies) {
            if (enemy.isAlive()) {
                aliveEnemies.push_back(&enemy);
            }
        }
        effect::trigger_all_marks(*mage, aliveEnemies, 1);
    }
    player->decayStatus();
    playerIsEnd[playerIndex] = true;
    logger::log->info("[Battle] Player {} ended turn in round {}", playerIndex, round);
    if (checkBattleResult() != BattleResult::ONGOING) {
        finishBattle();
        return true;
    }
    for (std::size_t i = 0; i < players.size(); ++i) {
        if (players[i]->isAlive() && !playerIsEnd[i]) {
            return true;
        }
    }
    enemyTurn();
    if (checkBattleResult() != BattleResult::ONGOING) {
        finishBattle();
        return true;
    }
    roundEnd();
    if (checkBattleResult() != BattleResult::ONGOING) {
        finishBattle();
        return true;
    }
    roundBegin();
    return true;
}

// 执行回合结算。
// 1. 遍历所有存活玩家，若本回合攻击次数为0，
//    触发 TURN_END_WITHOUT_ATTACK 类遗物。
// 2. 先按顺序结算存活玩家的中毒，再按顺序结算存活敌人的中毒；每次结算后检查胜负。
// 3. 将所有存活敌人的虚弱、易伤层数衰减。
// 4. 调用所有存活玩家的 roundEnd()。
// 每次遗物或中毒效果结算后若战斗结束，立即返回；不在此调用 finishBattle()。
void Battle::roundEnd() {
    logger::log->info("[Battle] Round {} ending", round);
    for (Player* player : players) {
        if (player->isAlive() && player->getAttackTimes() == 0) {
            triggerRelics(*player, RelicTrigger::TURN_END_WITHOUT_ATTACK);
            if (checkBattleResult() != BattleResult::ONGOING) {
                return;
            }
        }
    }
    for (Player* player : players) {
        if (player->isAlive()) {
            player->settlePoison();
            if (checkBattleResult() != BattleResult::ONGOING) {
                return;
            }
        }
    }
    for (Enemy& enemy : enemies) {
        if (enemy.isAlive()) {
            enemy.settlePoison();
            if (checkBattleResult() != BattleResult::ONGOING) {
                return;
            }
        }
    }
    for (Enemy& enemy : enemies) {
        if (enemy.isAlive()) {
            enemy.decayStatus();
        }
    }
    for (Player* player : players) {
        if (player->isAlive()) {
            player->roundEnd();
        }
    }
}

// 执行敌人行动阶段。
// 1. 清除所有存活敌人的护盾。
// 2. 按顺序遍历所有存活敌人。
// 3. 每个敌人行动前调用 refreshEnemyTargets()，获取当前锁定目标并按值复制当前行动列表。
// 4. 依次调用 executeEffect() 执行各个效果，同一组行动的单体效果沿用该组开始时的目标。
//    若当前敌人死亡则停止该敌人的后续行动；若单体目标死亡则跳过后续针对该目标的效果。
// 5. 每次效果后检查胜负，若战斗结束则直接返回，不在此调用 finishBattle()。
// 6. 若敌人仍存活且本组行动期间未进入狂暴，调用 nextAction() 推进序列。
// 狂暴后的新行动从 getCurrentAction() 获取，若本组行动期间进入狂暴则保留新序列的第一个行动。
void Battle::enemyTurn() {
    logger::log->info("[Battle] Enemy turn in round {}", round);
    for (Enemy& enemy : enemies) {
        if (enemy.isAlive()) {
            enemy.clearBlock();
        }
    }
    for (std::size_t i = 0; i < enemies.size(); ++i) {
        if (!enemies[i].isAlive()) {
            continue;
        }
        refreshEnemyTargets();
        int lockedTarget = enemyTargetIndices[i];
        bool wasEnraged = enemies[i].isEnraged();
        std::vector<Effect> currentAction = enemies[i].getCurrentAction();
        logger::log->info("[Battle] Enemy {} (id={}) acts: target={}, effects={}", i, enemies[i].getId(), lockedTarget, currentAction.size());
        for (const Effect& effect : currentAction) {
            if (!enemies[i].isAlive()) {
                break;
            }
            executeEffect(enemies[i], effect, lockedTarget);
            if (checkBattleResult() != BattleResult::ONGOING) {
                return;
            }
        }
        if (enemies[i].isAlive() && (wasEnraged || !enemies[i].isEnraged())) {
            enemies[i].nextAction();
        }
    }
}

// 检查并更新当前战斗结果，不执行战后结算。
// 1. 若战斗已经结束，直接返回已有 result。
// 2. 若所有玩家均已死亡，将 result 设置为 LOSE。
// 3. 否则，若所有敌人均已死亡，将 result 设置为 WIN。
// 4. 返回 result；双方同时死亡时判负。
BattleResult Battle::checkBattleResult() {
    if (result != BattleResult::ONGOING) {
        return result;
    }
    bool anyPlayerAlive = false;
    for (const Player* player : players) {
        if (player->isAlive()) {
            anyPlayerAlive = true;
            break;
        }
    }
    if (!anyPlayerAlive) {
        result = BattleResult::LOSE;
        return result;
    }
    bool anyEnemyAlive = false;
    for (const Enemy& enemy : enemies) {
        if (enemy.isAlive()) {
            anyEnemyAlive = true;
            break;
        }
    }
    if (!anyEnemyAlive) {
        result = BattleResult::WIN;
    }
    return result;
}

BattleResult Battle::getResult() const {
    return result;
}

int Battle::getRound() const {
    return round;
}

int Battle::getEnemyTargetIndex(int enemyIndex) const {
    return enemyTargetIndices.at(enemyIndex);
}

// 进行战斗结束结算。
// 若 result 为 WIN 且为单机战斗（仅一名玩家），触发存活玩家的 BATTLE_WIN 类遗物。
// 仅由 startBattle()、playCard() 或 endTurn() 在本次操作首次结束战斗时调用，避免重复结算。
void Battle::finishBattle() {
    logger::log->info("[Battle] Battle finished: {}, rounds={}", result == BattleResult::WIN ? "WIN" : "LOSE", round);
    if (result == BattleResult::WIN && players.size() == 1 && players[0]->isAlive()) {
        triggerRelics(*players[0], RelicTrigger::BATTLE_WIN);
    }
}

int Battle::getPlayerCount() const {
    return static_cast<int>(players.size());
}

const Player& Battle::getPlayer(int playerIndex) const {
    return *players[playerIndex];
}

const std::vector<Enemy>& Battle::getEnemies() const {
    return enemies;
}

bool Battle::isPlayerEnd(int playerIndex) const {
    return playerIsEnd[playerIndex];
}

} // namespace game::core
