// Player.cpp

#include <algorithm>

#include "entity/Player.h"
#include "utils/Random.h"

namespace game::core {

// TODO: 根据 PlayerDefinition 初始化玩家。
// 1. 使用参数列表初始化基类及部分成员
// 2. 根据 starting_deck 中的 card_id 和 count，查询卡牌定义并构造对应数量的 CardInstance，加入 masterDeck。
// 3. 根据 initial_relic 查询遗物定义，构造 RelicInstance。
// 4. 保存 reward_pool。抽牌堆、手牌及弃牌堆初始为空，在进入战斗时初始化。
Player::Player(
    const PlayerDefinition& definition,
    const GameDatabase& database
){

}

// 将 value 累加至 currentEnergy，能量没有上限。
void Player::applyEnergy(int value) {
    currentEnergy += value;
}

// 获取玩家当前的能量
int Player::getEnergy() const {
    return currentEnergy;
}

// 将value累加到nextEnergyPenalty中
void Player::applyEnergyPenalty(int value) {
    nextEnergyPenalty += value;
}

// TODO: 从抽牌堆中抽取 value 张卡牌。
// 1. 从抽牌堆中取出卡牌并加入手牌。
// 2. 若抽牌堆为空，则将弃牌堆洗牌后转入抽牌堆。
// 3. 若抽牌堆与弃牌堆均为空，则停止抽牌。
// 4. 手牌上限为10张，超出上限的卡牌进入弃牌堆。
void Player::drawCards(int value) {

}

// TODO: 设置玩家需要主动弃置的手牌数量。
// 若手牌数量不足或等于 value，则直接弃置全部手牌，pendingDiscardCount 为0。
// 否则将 pendingDiscardCount 设置为 value，等待玩家选择。
// 本函数不阻塞等待玩家输入。
void Player::discardCards(int value) {

}

// 获取当前回合攻击次数
int Player::getAttackTimes() const {
    return attackTimes;
}

// TODO: 从通用遗物池中随机获取 value 个尚未拥有的遗物。
// 若可选遗物数量不足，则获取全部剩余遗物。
void Player::randomRelics(int value) {

}

// TODO: 令玩家选择永久牌组中的 value 张卡牌并移除。
// 玩家选择卡牌的交互方式待确定。
void Player::removeCards(int value) {

}

// TODO: 从永久牌组中随机选择 value 张卡牌进行升级。
// 1. 排除已经升级或不支持升级的卡牌。
// 2. 不重复选择同一卡牌实例。
// 3. 若符合条件的卡牌不足，则升级全部符合条件的卡牌。
void Player::upgradeRandomCards(int value) {

}

// TODO: 从当前职业的卡牌奖励池中随机获取 count 张卡牌，
// 实例化后加入永久牌组。
void Player::randomCards(int count) {

}

// TODO: 令玩家从永久牌组中选择 count 张卡牌进行升级。
// 排除已经升级或不支持升级的卡牌。
void Player::upgradeSelectedCards(int count) {

}

// TODO: 根据 cardId 获取卡牌定义并实例化卡牌。
// 将生成的卡牌加入手牌，若手牌已满则加入弃牌堆。
// 生成的卡牌不加入永久牌组。
void Player::getCard(int cardId) {

}

// TODO: 初始化玩家的战斗状态。
// 1. 调用 resetBattleStatus() 重置基础战斗属性。
// 2. 清空手牌和弃牌堆。
// 3. 将永久牌组复制至抽牌堆，使用 random::engine 洗牌。
// 4. 清零攻击次数、能量惩罚及 pendingDiscardCount。
void Player::initialBattle(){

}

void Player::roundBegin(){
    clearBlock();
    attackTimes = 0;
    currentEnergy = std::max(0, 3 - nextEnergyPenalty);
    nextEnergyPenalty = 0;
    drawCards(5);
}

// 获取玩家持有的遗物列表。
const std::vector<RelicInstance>& Player::getRelics() const{
    return relics;
}

// TODO: 获取当前手牌列表。
const std::vector<CardInstance>& Player::getHand() const{

}

// TODO: 从手牌中取出指定下标的卡牌，
// 将其从手牌中移除，并返回该卡牌实例。
CardInstance Player::takeCard(int cardIndex){

}

// TODO: 将已经打出的卡牌加入弃牌堆。
void Player::discardPlayedCard(CardInstance card){

}

// TODO: 扣除 value 点当前能量。
// 能量是否充足由 Battle 提前判断。
void Player::consumeEnergy(int value){

}

// TODO: 将本回合攻击次数增加1。
void Player::addAttackTimes(){

}

// TODO: 结算玩家回合结束时的自身状态。
// 将剩余手牌全部移入弃牌堆，并清空手牌。
void Player::roundEnd(){

}

// TODO: 弃置指定下标的手牌。
// 1. 复用 takeCard() 和 discardPlayedCard() 完成弃牌。
// 2. 将 pendingDiscardCount 减少1。
// 下标及待弃牌数量的合法性由 Battle 保证。
void Player::discardCard(int cardIndex){

}

// 获取当前等待玩家主动弃置的手牌数量。
int Player::getPendingDiscardCount() const{
    return pendingDiscardCount;
}

} // namespace game::core
