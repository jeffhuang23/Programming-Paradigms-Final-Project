// Event.h

#ifndef EVENT_H
#define EVENT_H

#include <string>
#include <vector>

#include "data/EventDefinition.h"
#include "effect/Effect.h"
#include "entity/Player.h"

namespace game::core {
class EventOption {
private:
    std::string name;
    std::vector<Effect> effects;

public:
    EventOption(const EventOptionDefinition& definition);
    void execute(Player& player, int cardIndex = -1) const;
    const std::string& getName() const;
    const std::vector<Effect>& getEffects() const;
};

class Event {
private:
    std::string name;
    std::string description;
    std::vector<EventOption> options;

public:
    Event(const EventDefinition& definition);
    void selectOption(Player& player, int index, int cardIndex = -1) const;
    const std::string& getName() const;
    const std::string& getDescription() const;
    const std::vector<EventOption>& getOptions() const;
};
} // namespace game::core

#endif // EVENT_H
