// Watcher.h

#ifndef WATCHER
#define WATCHER

#include <string>
#include <vector>

#include "entity/Player.h"

namespace game::core {
enum class WatcherStatus {
    NUTURAL,
    ANGRY,
    CALM
};

class Watcher : public Player {
private:
    WatcherStatus currentStatus = WatcherStatus::NUTURAL;
    int statusChangeTime = 0;

public:
    Watcher(
        int id,
        std::string name,
        std::string chineseName,
        std::string asset,
        int maxHP,
        const std::vector<int>& cards,
        const std::vector<int>& relics
    ) : Player(id, name, chineseName, asset, maxHP, cards, relics) {
    }
};
} // namespace game::core
#endif