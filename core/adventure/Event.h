// Event.h

#ifndef EVENT_H
#define EVENT_H

#include "data/EventDefinition.h"
#include "effect/Effect.h"
#include "entity/Player.h"
#include <string>
#include <vector>

namespace game::core {
class EventOption{
private:
    std::string name;
    std::vector<Effect> effects;
public:
    EventOption(const EventOptionDefinition& definition);
    void execute(Player& player) const;
};

class Event{
private:
    std::string name;
    std::string description;
    std::vector<EventOption> options;
public:
    Event(const EventDefinition& definition);
    void selectOption(Player& player, int index) const;
};
}

#endif