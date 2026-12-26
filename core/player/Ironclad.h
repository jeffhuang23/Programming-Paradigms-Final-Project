// Ironclad.h

#ifndef IRONCLAD_H
#define IRONCLAD_H

#include "entity/Player.h"

namespace game::core {
class Ironclad : public Player {
public:
    Ironclad(const PlayerDefinition& definition, const GameDatabase& database) : Player(definition, database) {
    }
};
} // namespace game::core

#endif // IRONCLAD_H
