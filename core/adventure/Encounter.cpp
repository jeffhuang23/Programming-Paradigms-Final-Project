// Encounter.cpp

#include "adventure/Encounter.h"
#include "utils/Random.h"

namespace game::core {

// TODO: 根据 EncounterDefinition 构造遭遇战实例。
// 1. 将 definition.id 赋值给 id。
// 2. 根据 definition.name 确定 EncounterType：
//    early_battle / mid_battle -> NORMAL
//    elite_battle -> ELITE
//    boss_battle -> BOSS
// 3. 使用 random::engine 从 enemy_group 中等概率随机选择一个敌人组合，保存至 enemyID。
Encounter::Encounter(const EncounterDefinition& definition) {

}

// TODO: 获取当前遭遇战的类型。
EncounterType Encounter::getType() const {

}

// TODO: 获取当前遭遇战的敌人 ID 列表。
const std::vector<int>& Encounter::getEnemyID() const {

}

} // namespace game::core