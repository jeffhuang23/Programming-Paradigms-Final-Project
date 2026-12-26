// EventState.h

#ifndef EVENT_STATE_H
#define EVENT_STATE_H

#include <string>
#include <utility>
#include <vector>

#include "adventure/Event.h"
#include "effect/EffectType.h"

namespace game::client {
enum class EventSelectType {
    NONE,
    REMOVE_CARDS,
    UPGRADE_CARDS
};

struct EventState {
    std::string name;
    std::string description;
    std::vector<std::pair<EventSelectType, std::string>> options;

    EventState(const core::Event& event)
        : name(event.getName()),
          description(event.getDescription()) {
        for (const auto& option : event.getOptions()) {
            EventSelectType type = EventSelectType::NONE;
            for (const auto& effect : option.getEffects()) {
                if (effect.getType() == core::EffectType::REMOVE_CARDS) {
                    type = EventSelectType::REMOVE_CARDS;
                    break;
                }
                else if (effect.getType() == core::EffectType::UPGRADE_SELECTED_CARD) {
                    type = EventSelectType::UPGRADE_CARDS;
                    break;
                }
            }
            options.push_back(std::make_pair(type, option.getName()));
        }
    }
};
} // namespace game::client

#endif // EVENT_STATE_H
