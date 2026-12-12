// GameDatabase.cpp

#include <fstream>
#include <cstdlib>    // std::getenv
#include <stdexcept>  // std::runtime_error
#include <string>
#include <unordered_map>

#include <nlohmann/json.hpp>

#include "data/GameDatabase.h"
#include "utils/Logger.h"

namespace game::core {

template <typename DefinitionType>
static void loadData(std::string path, std::string key, std::unordered_map<int, DefinitionType>& definitions) {
    #ifdef __ANDROID__
    const char* root = std::getenv("SLAY_ASSET_ROOT");

    if (!root) {
        throw std::runtime_error("Android asset root not initialized");
    }

    path = std::string(root) + "/" + path;
#endif
    logger::log->debug("[GameDatabase] Loading {}", path);
    std::ifstream file(path);
    nlohmann::json data;
    file >> data;
    for (auto item : data.at(key)) {
        definitions[item.at("id").get<int>()] = item.get<DefinitionType>();
    }
    logger::log->info("[GameDatabase] Loaded {}: count={}, path={}", key, definitions.size(), path);
}

// 加载游戏所需的全部静态数据。
// 1. 使用 std::ifstream 读取 assets/data 中的七个 JSON 文件。
// 2. 使用 nlohmann::json 解析各文件，获取对应的数据数组。
// 3. 使用 get<Definition>() 将数组中的元素反序列化为对应的 Definition 对象。
// 4. 以各 Definition 对象的 id 为键，将对象存入对应的 unordered_map。
// 具体加载过程可以提取为模板辅助函数，避免重复代码。
GameDatabase::GameDatabase() {
    loadData("assets/data/cards.json", "cards", cards);
    loadData("assets/data/encounters.json", "encounters", encounters);
    loadData("assets/data/enemy.json", "enemies", enemies);
    loadData("assets/data/events.json", "events", events);
    loadData("assets/data/maps.json", "maps", maps);
    loadData("assets/data/players.json", "players", players);
    loadData("assets/data/relics.json", "relics", relics);
}

// 根据 id 查询卡牌定义，使用对应容器的 at() 方法。
const CardDefinition& GameDatabase::getCardDefinition(int id) const {
    return cards.at(id);
}

// 根据 id 查询怪物遭遇组合定义。
const EncounterDefinition& GameDatabase::getEncounterDefinition(int id) const {
    return encounters.at(id);
}

// 根据 id 查询怪物定义。
const EnemyDefinition& GameDatabase::getEnemyDefinition(int id) const {
    return enemies.at(id);
}

// 根据 id 查询冒险事件定义。
const EventDefinition& GameDatabase::getEventDefinition(int id) const {
    return events.at(id);
}

// 根据 id 查询地图节点定义。
const MapDefinition& GameDatabase::getMapDefinition(int id) const {
    return maps.at(id);
}

// 根据 id 查询玩家职业定义。
const PlayerDefinition& GameDatabase::getPlayerDefinition(int id) const {
    return players.at(id);
}

// 根据 id 查询遗物定义。
const RelicDefinition& GameDatabase::getRelicDefinition(int id) const {
    return relics.at(id);
}

const std::unordered_map<int, MapDefinition>& GameDatabase::getMapDefinitions() const {
    return maps;
}
} // namespace game::core