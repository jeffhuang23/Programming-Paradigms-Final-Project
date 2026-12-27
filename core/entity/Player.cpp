// Player.cpp

// drawCards()、discardCards()、discardCard()、takeCard()、randomRelics()、upgradeRandomCards() 由 Antigravity (Gemini) 辅助生成，经人工审核及边界测试验证无误后使用（详见 docs/ai-records/009-dev-chat-transcript.md）

#include <algorithm>
#include <cstddef>
#include <random>
#include <utility>
#include <vector>

#include "entity/Player.h"
#include "utils/Logger.h"
#include "utils/Random.h"

namespace game::core {
// 根据 PlayerDefinition 初始化玩家。
// 1. 使用参数列表初始化基类及部分成员
// 2. 根据 starting_deck 中的 card_id 和 count，查询卡牌定义并构造对应数量的 CardInstance，加入 masterDeck。
// 3. 根据 initial_relic 查询遗物定义，构造 RelicInstance。
// 4. 保存 reward_pool。抽牌堆、手牌及弃牌堆初始为空，在进入战斗时初始化。
Player::Player(
    const PlayerDefinition& definition,
    const GameDatabase& database
) : Character(definition.id, definition.name, definition.chinese_name, definition.asset, definition.max_hp),
    database(database),
    currentEnergy(definition.base_energy),
    rewardPool(definition.reward_pool) {
    for (const PlayerStartingDeckDefinition& deckEntry : definition.starting_deck) {
        const CardDefinition& cardDef = database.getCardDefinition(deckEntry.card_id);
        for (int i = 0; i < deckEntry.count; ++i) {
            masterDeck.emplace_back(cardDef);
        }
    }
    relics.emplace_back(database.getRelicDefinition(definition.initial_relic));
}

// 将 value 累加至 currentEnergy，能量没有上限。
void Player::applyEnergy(int value) {
    currentEnergy += value;
    logger::log->debug("[Player] {} (id={}) gained energy: delta={}, current={}", getName(), getId(), value, currentEnergy);
}

// 获取玩家当前的能量
int Player::getEnergy() const {
    return currentEnergy;
}

// 将value累加到nextEnergyPenalty中
void Player::applyEnergyPenalty(int value) {
    nextEnergyPenalty += value;
    logger::log->debug("[Player] {} (id={}) energy penalty: delta={}, next={}", getName(), getId(), value, nextEnergyPenalty);
}

// 从抽牌堆中抽取 value 张卡牌。
// 1. 从抽牌堆中取出卡牌并加入手牌。
// 2. 若抽牌堆为空，则将弃牌堆洗牌后转入抽牌堆。
// 3. 若抽牌堆与弃牌堆均为空，则停止抽牌。
// 4. 手牌上限为10张，超出上限的卡牌进入弃牌堆。
void Player::drawCards(int value) {
    for (int i = 0; i < value; ++i) {
        if (drawPile.empty()) {
            if (discardPile.empty()) {
                break;
            }
            logger::log->debug("[Player] {} (id={}) reshuffles {} discarded cards", getName(), getId(), discardPile.size());
            std::shuffle(discardPile.begin(), discardPile.end(), random::engine);
            for (CardInstance& card : discardPile) {
                drawPile.push_back(std::move(card));
            }
            discardPile.clear();
        }
        CardInstance drawnCard = std::move(drawPile.back());
        drawPile.pop_back();
        if (hand.size() < 10) {
            logger::log->debug("[Player] {} (id={}) drew card {} ({})", getName(), getId(), drawnCard.getId(), drawnCard.getName());
            hand.push_back(std::move(drawnCard));
        }
        else {
            logger::log->debug("[Player] {} (id={}) drew card {} but hand is full; discarded", getName(), getId(), drawnCard.getId());
            discardPile.push_back(std::move(drawnCard));
        }
    }
}

// 设置玩家需要主动弃置的手牌数量。
// 若手牌数量不足或等于 value，则直接弃置全部手牌，pendingDiscardCount 为0。
// 否则将 pendingDiscardCount 设置为 value，等待玩家选择。
// 本函数不阻塞等待玩家输入。
void Player::discardCards(int value) {
    if (static_cast<int>(hand.size()) <= value) {
        for (CardInstance& card : hand) {
            discardPile.push_back(std::move(card));
        }
        hand.clear();
        pendingDiscardCount = 0;
    }
    else {
        pendingDiscardCount = value;
    }
    logger::log->debug("[Player] {} (id={}) discard request: count={}, pending={}", getName(), getId(), value, pendingDiscardCount);
}

// 获取当前回合攻击次数
int Player::getAttackTimes() const {
    return attackTimes;
}

// 从通用遗物池中随机获取 value 个尚未拥有的遗物。
// 若可选遗物数量不足，则获取全部剩余遗物。
void Player::randomRelics(int value) {
    std::vector<int> candidatePool = {5, 6, 7};
    std::vector<int> availableRelics;
    for (int relicId : candidatePool) {
        bool alreadyOwned = false;
        for (const RelicInstance& ownedRelic : relics) {
            if (ownedRelic.getId() == relicId) {
                alreadyOwned = true;
                break;
            }
        }
        if (!alreadyOwned) {
            availableRelics.push_back(relicId);
        }
    }
    std::shuffle(availableRelics.begin(), availableRelics.end(), random::engine);
    int acquireCount = std::min(value, static_cast<int>(availableRelics.size()));
    for (int i = 0; i < acquireCount; ++i) {
        relics.emplace_back(database.getRelicDefinition(availableRelics[i]));
        logger::log->info("[Player] {} (id={}) acquired relic {}", getName(), getId(), availableRelics[i]);
    }
}

// 令玩家选择永久牌组中的 value 张卡牌并移除。
void Player::removeCard(int cardIndex) {
    logger::log->info("[Player] {} (id={}) removes card: index={}", getName(), getId(), cardIndex);
    masterDeck.erase(masterDeck.begin() + cardIndex);
}

// 从永久牌组中随机选择 value 张卡牌进行升级。
// 1. 排除已经升级或不支持升级的卡牌。
// 2. 不重复选择同一卡牌实例。
// 3. 若符合条件的卡牌不足，则升级全部符合条件的卡牌。
void Player::upgradeRandomCards(int value) {
    std::vector<CardInstance*> candidates;
    for (CardInstance& card : masterDeck) {
        if (card.canUpgrade()) {
            candidates.push_back(&card);
        }
    }
    std::shuffle(candidates.begin(), candidates.end(), random::engine);
    int upgradeCount = std::min(value, static_cast<int>(candidates.size()));
    for (int i = 0; i < upgradeCount; ++i) {
        candidates[i]->cardUpgrade();
        logger::log->info("[Player] {} (id={}) upgraded card {}", getName(), getId(), candidates[i]->getId());
    }
}

// 从当前职业的卡牌奖励池中随机获取 count 张卡牌，
// 实例化后加入永久牌组。
void Player::randomCards(int count) {
    if (rewardPool.empty()) {
        return;
    }
    std::uniform_int_distribution<std::size_t> dist(0, rewardPool.size() - 1);
    for (int i = 0; i < count; ++i) {
        int cardId = rewardPool[dist(random::engine)];
        masterDeck.emplace_back(database.getCardDefinition(cardId));
        logger::log->info("[Player] {} (id={}) acquired random card {}", getName(), getId(), cardId);
    }
}

// 令玩家从永久牌组中选择 count 张卡牌进行升级。
void Player::upgradeSelectedCard(int cardIndex) {
    masterDeck[cardIndex].cardUpgrade();
    logger::log->info("[Player] {} (id={}) upgrade selected card: index={}, cardID={}, upgraded={}", getName(), getId(), cardIndex, masterDeck[cardIndex].getId(), masterDeck[cardIndex].isUpgraded());
}

// 根据 cardId 获取卡牌定义并实例化卡牌。
// 将生成的卡牌加入手牌，若手牌已满则加入弃牌堆。
// 生成的卡牌不加入永久牌组。
void Player::getCard(int cardId) {
    CardInstance newCard(database.getCardDefinition(cardId));
    logger::log->debug("[Player] {} (id={}) generated card {}: destination={}", getName(), getId(), cardId, hand.size() < 10 ? "hand" : "discard");
    if (hand.size() < 10) {
        hand.push_back(std::move(newCard));
    }
    else {
        discardPile.push_back(std::move(newCard));
    }
}

// 初始化玩家的战斗状态。
// 1. 调用 resetBattleStatus() 重置基础战斗属性。
// 2. 清空手牌和弃牌堆。
// 3. 将永久牌组复制至抽牌堆，使用 random::engine 洗牌。
// 4. 清零攻击次数、能量惩罚及 pendingDiscardCount。
void Player::initialBattle() {
    resetBattleStatus();
    hand.clear();
    discardPile.clear();
    drawPile = masterDeck;
    std::shuffle(drawPile.begin(), drawPile.end(), random::engine);
    logger::log->debug("[Player] {} (id={}) initialized and shuffled {} cards", getName(), getId(), drawPile.size());
    attackTimes = 0;
    nextEnergyPenalty = 0;
    pendingDiscardCount = 0;
}

void Player::roundBegin() {
    clearBlock();
    attackTimes = 0;
    currentEnergy = std::max(0, 3 - nextEnergyPenalty);
    logger::log->debug("[Player] {} (id={}) round energy reset: current={}, penalty={}", getName(), getId(), currentEnergy, nextEnergyPenalty);
    nextEnergyPenalty = 0;
    drawCards(5);
}

// 获取玩家持有的遗物列表。
const std::vector<RelicInstance>& Player::getRelics() const {
    return relics;
}

// 获取当前手牌列表。
const std::vector<CardInstance>& Player::getHand() const {
    return hand;
}

// 从手牌中取出指定下标的卡牌，
// 将其从手牌中移除，并返回该卡牌实例。
CardInstance Player::takeCard(int cardIndex) {
    CardInstance takenCard = std::move(hand[cardIndex]);
    hand.erase(hand.begin() + cardIndex);
    return takenCard;
}

// 将已经打出的卡牌加入弃牌堆。
void Player::discardPlayedCard(CardInstance card) {
    discardPile.push_back(std::move(card));
}

// 扣除 value 点当前能量。
// 能量是否充足由 Battle 提前判断。
void Player::consumeEnergy(int value) {
    currentEnergy -= value;
    logger::log->debug("[Player] {} (id={}) consumed energy: cost={}, current={}", getName(), getId(), value, currentEnergy);
}

// 将本回合攻击次数增加1。
void Player::addAttackTimes() {
    ++attackTimes;
}

// 结算玩家回合结束时的自身状态。
// 将剩余手牌全部移入弃牌堆，并清空手牌。
void Player::roundEnd() {
    logger::log->debug("[Player] {} (id={}) discards {} remaining cards", getName(), getId(), hand.size());
    for (CardInstance& card : hand) {
        discardPile.push_back(std::move(card));
    }
    hand.clear();
}

// 弃置指定下标的手牌。
// 1. 复用 takeCard() 和 discardPlayedCard() 完成弃牌。
// 2. 将 pendingDiscardCount 减少1。
// 下标及待弃牌数量的合法性由 Battle 保证。
void Player::discardCard(int cardIndex) {
    discardPlayedCard(takeCard(cardIndex));
    --pendingDiscardCount;
    logger::log->debug("[Player] {} (id={}) pending discards: {}", getName(), getId(), pendingDiscardCount);
}

// 获取当前等待玩家主动弃置的手牌数量。
int Player::getPendingDiscardCount() const {
    return pendingDiscardCount;
}

// 复制 rewardPool，使用 random::engine 洗牌，
// 取出前 count 张卡牌的 ID 并返回，不修改原奖励池。
std::vector<int> Player::randomRewardCards(int count) const {
    std::vector<int> shuffledPool = rewardPool;
    std::shuffle(shuffledPool.begin(), shuffledPool.end(), random::engine);
    int resultCount = std::min(count, static_cast<int>(shuffledPool.size()));
    shuffledPool.resize(static_cast<std::size_t>(resultCount));
    return shuffledPool;
}

// 通过 database 获取卡牌定义，
// 构造 CardInstance 并加入 masterDeck。
void Player::addCard(int cardId) {
    masterDeck.emplace_back(database.getCardDefinition(cardId));
    logger::log->info("[Player] {} (id={}) acquired card {}", getName(), getId(), cardId);
}

const std::vector<CardInstance>& Player::getMasterDeck() const {
    return masterDeck;
}

int Player::getDrawPileSize() const {
    return static_cast<int>(drawPile.size());
}

int Player::getDiscardPileSize() const {
    return static_cast<int>(discardPile.size());
}

int Player::getNextEnergyPenalty() const {
    return nextEnergyPenalty;
}

} // namespace game::core
