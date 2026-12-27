// EffectFunctions.h

#ifndef EFFECT_FUNCTIONS_H
#define EFFECT_FUNCTIONS_H

#include <vector>

#include "entity/Character.h"

namespace game::core::effect {
void damage(Character& source, const std::vector<Character*>& target, int value);
void block(Character&, const std::vector<Character*>& target, int value);
void heal(Character&, const std::vector<Character*>& target, int value);
void strength(Character&, const std::vector<Character*>& target, int value);
void poison(Character& source, const std::vector<Character*>& target, int value);
void weak(Character&, const std::vector<Character*>& target, int value);
void vulnerable(Character&, const std::vector<Character*>& target, int value);
void multiply_poison(Character&, const std::vector<Character*>& target, int value);
void consume_poison_damage(Character& source, const std::vector<Character*>& target, int value);
void energy(Character&, const std::vector<Character*>& target, int value);
void reduce_energy(Character&, const std::vector<Character*>& target, int value);
void draw(Character&, const std::vector<Character*>& target, int value);
void discard(Character&, const std::vector<Character*>& target, int value);
void get_card(Character&, const std::vector<Character*>& target, int value);
void rotate_damage(Character& source, const std::vector<Character*>& target, int value);
void infinite_blades(Character&, const std::vector<Character*>& target, int value);
void generate_lightning(Character& source, const std::vector<Character*>& target, int value);
void generate_frost(Character& source, const std::vector<Character*>& target, int value);
void evoke_mark(Character& source, const std::vector<Character*>& target, int value);
void static_discharge(Character&, const std::vector<Character*>& target, int value);
void trigger_all_marks(Character& source, const std::vector<Character*>& target, int value);
void angry_mood(Character&, const std::vector<Character*>& target, int value);
void calm_mood(Character&, const std::vector<Character*>& target, int value);
void mind_castle(Character&, const std::vector<Character*>& target, int value);
void if_angry_mood_damage(Character& source, const std::vector<Character*>& target, int value);
void other_mood_damage(Character& source, const std::vector<Character*>& target, int value);
void random_relic(Character&, const std::vector<Character*>& target, int value);
void remove_cards(Character&, const std::vector<Character*>& target, int value);
void heal_proportion(Character&, const std::vector<Character*>& target, int value);
void upgrade_random_card(Character&, const std::vector<Character*>& target, int value);
void add_max_hp(Character&, const std::vector<Character*>& target, int value);
void random_cards(Character&, const std::vector<Character*>& target, int value);
void upgrade_selected_card(Character&, const std::vector<Character*>& target, int value);
} // namespace game::core::effect

#endif // EFFECT_FUNCTIONS_H
