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
    WatcherStatus getStatus() const; // 获取观者当前状态
    virtual int applyDamage(double value) override; // 对观者重载applyDamage
    void changeStatus(WatcherStatus status); // 切换观者状态
    int getStatusChangeTime() const; // 获取观者切换次数
};
} // namespace game::core
#endif