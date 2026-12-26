// Encounter.h

#ifndef ENCOUNTER_H
#define ENCOUNTER_H

#include <vector>

#include "data/EncounterDefinition.h"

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

#endif // ENCOUNTER_H
