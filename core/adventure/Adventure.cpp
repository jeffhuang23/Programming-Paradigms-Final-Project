// Adventure.cpp

#include <memory>
#include <vector>

#include "adventure/Adventure.h"
#include "enemy/Enemy.h"
#include "player/Ironclad.h"
#include "player/Mage.h"
#include "player/Silent.h"
#include "player/Watcher.h"
#include "utils/Logger.h"

namespace game::core {

// 初始化单机冒险。
// 1. 使用初始化列表初始化 database。
// 2. 根据 playerID 获取 PlayerDefinition。
// 3. 根据 playerID 创建对应的职业对象，使用 unique_ptr 保存
// 4. 遍历 database.getMapDefinitions()，构造所有 MapNode 对象并存入 map。
Adventure::Adventure(const GameDatabase& database, int playerID)
    : database(database) {
    const auto& definition = database.getPlayerDefinition(playerID);
    if (playerID == 1) {
        player = std::make_unique<Ironclad>(definition, database);
    }
    else if (playerID == 2) {
        player = std::make_unique<Silent>(definition, database);
    }
    else if (playerID == 3) {
        player = std::make_unique<Mage>(definition, database);
    }
    else if (playerID == 4) {
        player = std::make_unique<Watcher>(definition, database);
    }
    for (const auto& entry : database.getMapDefinitions()) {
        map.emplace_back(entry.second);
    }
    logger::log->info("[Adventure] Create adventure with playerID {}", playerID);
}

// 获取当前可以进入的地图节点 ID。
// 1. 若 currentNodeID 为 -1，返回所有 level 为 1 的节点 ID。
// 2. 否则根据 currentNodeID 查找当前 MapNode，返回其 getNextID()。
std::vector<int> Adventure::getAvailableNodes() const {
    std::vector<int> availableNodes;
    if (currentNodeID == -1) {
        for (const auto& node : map) {
            if (node.getLevel() == 1) {
                availableNodes.push_back(node.getID());
            }
        }
    }
    else {
        for (const auto& node : map) {
            if (node.getID() == currentNodeID) {
                return node.getNextID();
            }
        }
    }
    return availableNodes;
}

// 进入指定地图节点。
// 1. 根据 nodeID 在 map 中查找对应的 MapNode。
// 2. 将 currentNodeID 更新为 nodeID。
// 3. 调用 randomTypeID() 随机获取遭遇战或事件的 ID。
// 4. 根据 getType() 调用 startBattle() 或 startEvent()。
void Adventure::selectNode(int nodeID) {
    for (const auto& node : map) {
        if (node.getID() == nodeID) {
            currentNodeID = nodeID;
            logger::log->info("[Adventure] Enter node {}", nodeID);
            int typeID = node.randomTypeID();
            if (node.getType() == MapNodeType::ENCOUNTER) {
                startBattle(typeID);
            }
            else if (node.getType() == MapNodeType::EVENT) {
                startEvent(typeID);
            }
            return;
        }
    }
}

// 创建并开始战斗。
// 1. 根据 encounterID 获取 EncounterDefinition，构造 Encounter。
// 2. 保存 Encounter 的类型至 encounterType。
// 3. 遍历 Encounter::getEnemyID()，根据 EnemyDefinition 构造 Enemy
// 对象，multiplayer 为 false。
// 4. 使用 player.get() 和敌人列表，通过 emplace 构造 Battle。
// 5. 将 state 设置为 BATTLE。
// 6. 调用 battle->startBattle()。
// 7. 调用 checkBattleResult() 检查战斗结果。
void Adventure::startBattle(int encounterID) {
    logger::log->info("[Adventure] Start Battle with encounterID {}", encounterID);
    Encounter encounter(database.getEncounterDefinition(encounterID));
    encounterType = encounter.getType();
    std::vector<Enemy> enemies;
    for (int enemyID : encounter.getEnemyID()) {
        enemies.emplace_back(database.getEnemyDefinition(enemyID), false);
    }
    std::vector<Player*> players{player.get()};
    battle.emplace(players, enemies);
    state = AdventureState::BATTLE;
    battle->startBattle();
    checkBattleResult();
}

// 创建当前事件。
// 1. 根据 eventID 获取 EventDefinition。
// 2. 使用 event.emplace() 构造 Event。
// 3. 将 state 设置为 EVENT。
void Adventure::startEvent(int eventID) {
    logger::log->info("[Adventure] Start Event with eventID {}", eventID);
    event.emplace(database.getEventDefinition(eventID));
    state = AdventureState::EVENT;
}

// 调用 Battle::playCard()，玩家下标固定为 0。操作成功后调用
// checkBattleResult()。返回 Battle::playCard() 的返回值。
bool Adventure::playCard(int cardIndex, int targetIndex) {
    bool result = battle->playCard(0, cardIndex, targetIndex);
    if (result) {
        logger::log->info("[Adventure] Succeed in playing card {} to {}", cardIndex, targetIndex);
        checkBattleResult();
    }
    else {
        logger::log->info("[Adventure] Failed to play card {} to {}", cardIndex, targetIndex);
    }
    return result;
}

// 调用 Battle::discardCard()，玩家下标固定为 0。返回 Battle::discardCard()
// 的返回值。
bool Adventure::discardCard(int cardIndex) {
    bool result = battle->discardCard(0, cardIndex);
    if (result) {
        logger::log->info("[Adventure] Succeed in discarding card {}", cardIndex);
    }
    else {
        logger::log->info("[Adventure] Failed to discard card {}", cardIndex);
    }
    return result;
}

// 调用 Battle::endTurn()，玩家下标固定为 0。操作成功后调用
// checkBattleResult()。返回 Battle::endTurn() 的返回值。
bool Adventure::endTurn() {
    bool result = battle->endTurn(0);
    if (result) {
        checkBattleResult();
        logger::log->info("[Adventure] Succeed in ending turn");
    }
    else {
        logger::log->info("[Adventure] Failed to end turn");
    }
    return result;
}

// 检查当前战斗结果。
// 1. 若结果为 ONGOING，直接返回。
// 2. 若结果为 LOSE，将 state 设置为 LOSE。
// 3. 若结果为 WIN：
//    - BOSS：将 state 设置为 WIN，不发放奖励。
//    - ELITE：调用 player->randomRelics(1)，获得随机遗物。
//    - NORMAL / ELITE：调用 player->randomRewardCards(3)，保存至
//    rewardCards，将 state 设置为 REWARD。
// 4. 战斗结束后调用 battle.reset()，销毁当前 Battle。
// 本函数只处理已经完成战后结算的 Battle，不重复触发战后遗物效果。
void Adventure::checkBattleResult() {
    BattleResult result = battle->getResult();
    if (result == BattleResult::ONGOING) {
        return;
    }
    else if (result == BattleResult::LOSE) {
        state = AdventureState::LOSE;
        logger::log->info("[Adventure] Battle lost");
    }
    else if (result == BattleResult::WIN) {
        if (encounterType == EncounterType::BOSS) {
            state = AdventureState::WIN;
            logger::log->info("[Adventure] Boss battle won");
        }
        else if (encounterType == EncounterType::ELITE || encounterType == EncounterType::NORMAL) {
            logger::log->info("[Adventure] Battle won, entering reward stage");
            if (encounterType == EncounterType::ELITE) {
                player->randomRelics(1);
            }
            rewardCards = player->randomRewardCards(3);
            state = AdventureState::REWARD;
        }
    }
    battle.reset();
}

// 执行当前事件的指定选项。
// 1. 调用 event->selectOption(*player, optionIndex)。
// 2. 调用 event.reset()，销毁当前 Event。
// 3. 若玩家仍然存活，将 state 设置为 MAP；否则将 state 设置为 LOSE。
void Adventure::selectOption(int optionIndex, int cardIndex) {
    logger::log->info("[Adventure] Select event option {}", optionIndex);
    event->selectOption(*player, optionIndex, cardIndex);
    event.reset();
    if (player->isAlive()) {
        state = AdventureState::MAP;
    }
    else {
        state = AdventureState::LOSE;
    }
}

// 领取指定卡牌奖励。
// 1. 根据 index 获取 rewardCards 中对应的卡牌 ID。
// 2. 调用 player->addCard()，将卡牌加入永久牌组。
// 3. 清空 rewardCards。
// 4. 将 state 设置为 MAP。
void Adventure::selectReward(int index) {
    int cardID = rewardCards.at(index);
    logger::log->info("[Adventure] Select reward: index={}, cardID={}", index, cardID);
    player->addCard(cardID);
    rewardCards.clear();
    state = AdventureState::MAP;
}

// 跳过本次卡牌奖励。
// 清空 rewardCards，将 state 设置为 MAP。
void Adventure::skipReward() {
    logger::log->info("[Adventure] Skip reward");
    rewardCards.clear();
    state = AdventureState::MAP;
}

// 获取当前冒险状态。
AdventureState Adventure::getState() const {
    return state;
}

const Player& Adventure::getPlayer() const {
    return *player;
}

const std::vector<MapNode>& Adventure::getMap() const {
    return map;
}

int Adventure::getCurrentNodeID() const {
    return currentNodeID;
}

const Battle* Adventure::getBattle() const {
    return battle.has_value() ? &battle.value() : nullptr;
}

const Event* Adventure::getEvent() const {
    return event.has_value() ? &event.value() : nullptr;
}

const std::vector<int>& Adventure::getRewardCards() const {
    return rewardCards;
}

EncounterType Adventure::getEncounterType() const {
    return encounterType;
}

} // namespace game::core