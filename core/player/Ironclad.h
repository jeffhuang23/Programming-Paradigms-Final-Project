// Ironcald.h

#ifndef IRONCLAD
#define IRONCLAD

#include "entity/Player.h"

namespace game::core {
class Ironclad : public Player {
public:
    Ironclad(const PlayerDefinition& definition, const GameDatabase& database) : Player(definition, database) {
    }
};
} // namespace game::core

#endif