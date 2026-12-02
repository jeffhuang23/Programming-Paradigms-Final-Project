// Battle.cpp

#include "battle/Battle.h"

namespace game::core {
Battle::Battle(const std::vector<Player*>& players, const std::vector<Enemy>& enemies){

}

// TODO: 初始化新回合。
// 1. 重置所有玩家的回合结束标记。
// 2. 遍历所有存活玩家：
//    - 清除上一回合剩余的护盾。
//    - 重置本回合攻击次数。
//    - 抽取5张卡牌。
//    - 恢复基础能量，并结算能量惩罚。
//    - 触发职业专属的回合开始效果（如无限刀刃）。
// 3. 生成并锁定所有存活敌人的行动意图。
// 4. 将战斗阶段设置为 PLAYER。
void Battle::roundBegin(){

}

// TODO: 开始战斗，用于完成战斗前的准备
// 1. 初始化所有玩家的战斗状态
// 2. 初始化回合数及玩家回合结束标记
// 3. 调用回合开始函数
// 4. 按顺序触发所有存活玩家的 BATTLE_START 类遗物。
void Battle::startBattle(){

}

// TODO: 玩家打出卡牌
// 1. 
void Battle::playCard(int playerIndex, int cardIndex, int targetIndex){

}
}