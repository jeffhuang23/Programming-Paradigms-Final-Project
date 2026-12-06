// CharacterState.h

#ifndef CHARACTER_STATE_H
#define CHARACTER_STATE_H

#include "entity/Character.h"

namespace game::client {
struct CharacterState {
    int currentHP = 0;
    int maxHP = 0;
    int block = 0;
    int strength = 0;
    int weak = 0;
    int vulnerable = 0;
    int poison = 0;
    bool alive = false;

    CharacterState(const game::core::Character& character) : currentHP(character.getCurrentHP()),
                                                             maxHP(character.getMaxHP()),
                                                             block(character.getBlock()),
                                                             strength(character.getStrength()),
                                                             weak(character.getWeak()),
                                                             vulnerable(character.getVulnerable()),
                                                             poison(character.getPoison()),
                                                             alive(character.isAlive()) {
    }
};
} // namespace game::client

#endif