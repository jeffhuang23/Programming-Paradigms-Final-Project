// PlayerState.h

#ifndef PLAYER_STATE_H
#define PLAYER_STATE_H

#include <deque>
#include <string>
#include <variant>

#include "CharacterState.h"
#include "entity/Player.h"
#include "player/Ironclad.h"
#include "player/Mage.h"
#include "player/Silent.h"
#include "player/Watcher.h"

namespace game::client {
struct SilentSpecial {
    int infiniteBlade = 0;
};

struct MageSpecial {
    std::deque<core::MarkType> marks;
    int staticDischarge = 0;
};

struct WatcherSpecial {
    core::WatcherStatus status = core::WatcherStatus::NEUTRAL;
    int statusChangeTime = 0;
};

struct IroncladSpecial {
};

struct PlayerState : public CharacterState {
    int id = 0;
    std::string name;
    std::string asset;
    int energy = 0;
    int attackTimes = 0;
    int nextEnergyPenalty = 0;
    std::variant<IroncladSpecial, SilentSpecial, MageSpecial, WatcherSpecial> specialState;

    PlayerState(const core::Player& player)
        : CharacterState(player),
          id(player.getId()),
          name(player.getName()),
          asset(player.getAsset()),
          energy(player.getEnergy()),
          attackTimes(player.getAttackTimes()),
          nextEnergyPenalty(player.getNextEnergyPenalty()),
          specialState(IroncladSpecial()) {
        if (const auto ironclad = dynamic_cast<const core::Ironclad*>(&player)) {
            specialState = IroncladSpecial();
        }
        else if (const auto watcher = dynamic_cast<const core::Watcher*>(&player)) {
            specialState = WatcherSpecial{watcher->getStatus(), watcher->getStatusChangeTime()};
        }
        else if (const auto mage = dynamic_cast<const core::Mage*>(&player)) {
            specialState = MageSpecial{mage->getMarks(), mage->getStaticDischarge()};
        }
        else if (const auto silent = dynamic_cast<const core::Silent*>(&player)) {
            specialState = SilentSpecial{silent->getInfiniteBlade()};
        }
    }
};
} // namespace game::client

#endif