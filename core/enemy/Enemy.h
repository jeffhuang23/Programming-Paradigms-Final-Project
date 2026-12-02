#ifndef ENEMY
#define ENEMY

#include <vector>

#include "entity/Character.h"
#include "effect/Effect.h"
#include "data/EnemyDefinition.h"

namespace game::core {

class Enemy : public Character {
private:
    std::vector<std::vector<Effect>> actions;
    std::vector<std::vector<Effect>> enrage;

    double threshold = 0;
    int nextActionIndex = 0;
    bool enraged = false;

public:
    Enemy(const EnemyDefinition& definition, bool multiplayer);
    virtual void loseHP(int value) override;
    const std::vector<Effect>& getCurrentAction() const;
    void nextAction();
    bool isEnraged() const;
};
} // namespace game::core

#endif