// GameDatabase.h

#ifndef GAME_DATABASE_H
#define GAME_DATABASE_H

#include <unordered_map>

#include <nlohmann/json.hpp>

#include "data/CardDefinition.h"
#include "data/EncounterDefinition.h"
#include "data/EnemyDefinition.h"
#include "data/EventDefinition.h"
#include "data/MapDefinition.h"
#include "data/PlayerDefinition.h"
#include "data/RelicDefinition.h"

namespace game::core {
class GameDatabase {
private:
    std::unordered_map<int, CardDefinition> cards;
    std::unordered_map<int, EncounterDefinition> encounters;
    std::unordered_map<int, EnemyDefinition> enemies;
    std::unordered_map<int, EventDefinition> events;
    std::unordered_map<int, MapDefinition> maps;
    std::unordered_map<int, PlayerDefinition> players;
    std::unordered_map<int, RelicDefinition> relics;

public:
    GameDatabase();
    const CardDefinition& getCardDefinition(int id) const;
    const EncounterDefinition& getEncounterDefinition(int id) const;
    const EnemyDefinition& getEnemyDefinition(int id) const;
    const EventDefinition& getEventDefinition(int id) const;
    const MapDefinition& getMapDefinition(int id) const;
    const PlayerDefinition& getPlayerDefinition(int id) const;
    const RelicDefinition& getRelicDefinition(int id) const;
    const std::unordered_map<int, MapDefinition>& getMapDefinitions() const;
};
} // namespace game::core

#endif // GAME_DATABASE_H
