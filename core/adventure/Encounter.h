// Encounter.h

#ifndef ENCOUNTER_H
#define ENCOUNTER_H

#include "data/EncounterDefinition.h"
#include <vector>

namespace game::core {
enum class EncounterType {
    NORMAL,
    ELITE,
    BOSS
};

class Encounter {
private:
    int id;
    EncounterType type;
    std::vector<int> enemyID;

public:
    Encounter(const EncounterDefinition& definition);
    EncounterType getType() const;
    const std::vector<int>& getEnemyID() const;
};
} // namespace game::core

#endif