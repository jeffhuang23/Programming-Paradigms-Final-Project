// Battle.cpp

#include "battle/Battle.h"
#include "entity/Player.h"
#include "relic/Relic.h"

namespace game::core {
// TODO: 初始化玩家列表及敌人列表。
// 根据玩家数量初始化 playerIsEnd，初始值均为 false。
Battle::Battle(const std::vector<Player*>& players, const std::vector<Enemy>& enemies){

}

// TODO: 初始化新回合。
// 1. 重置所有玩家的回合结束标记。
// 2. 调用所有存活玩家的 roundBegin()。
// 3. 生成并锁定所有存活敌人的行动意图。
void Battle::roundBegin(){

}

// TODO: 开始战斗，用于完成战斗前的准备
// 1. 初始化所有玩家的战斗状态
// 2. 初始化回合数及玩家回合结束标记
// 3. 调用回合开始函数
// 4. 按顺序触发所有存活玩家的 BATTLE_START 类遗物。
void Battle::startBattle(){

}

// TODO: 触发指定玩家在对应时机生效的遗物。
// 1. 按装备顺序遍历玩家持有的遗物。
// 2. 遍历遗物的效果列表，筛选 trigger 匹配的效果。
// 3. 执行对应效果。
// 对于第三次攻击触发的遗物，若本次为群体攻击，
// 则随机选择一个存活敌人作为目标。
void Battle::triggerRelics(Player& player, RelicTrigger trigger, int targetIndex){
    
}

// TODO: 玩家打出卡牌
// 1. 
void Battle::playCard(int playerIndex, int cardIndex, int targetIndex){

}
}