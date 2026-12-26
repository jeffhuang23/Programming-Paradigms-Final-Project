// RelicState.h

#ifndef RELIC_STATE_H
#define RELIC_STATE_H

#include <string>

#include "relic/Relic.h"

namespace game::client {
struct RelicState {
    int id = 0;
    std::string name;
    std::string description;
    std::string asset;

    RelicState(const core::RelicInstance& relic)
        : id(relic.getId()),
          name(relic.getName()),
          description(relic.getDescription()),
          asset(relic.getAsset()) {
    }
};
} // namespace game::client

#endif // RELIC_STATE_H
