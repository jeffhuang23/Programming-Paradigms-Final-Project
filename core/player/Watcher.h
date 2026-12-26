// Watcher.h

#ifndef WATCHER_H
#define WATCHER_H

#include "entity/Player.h"

namespace game::core {
enum class WatcherStatus {
    NEUTRAL,
    ANGRY,
    CALM
};

class Watcher : public Player {
private:
    WatcherStatus currentStatus = WatcherStatus::NEUTRAL;
    int statusChangeTime = 0;

public:
    Watcher(const PlayerDefinition& definition, const GameDatabase& database) : Player(definition, database) {
    }

    WatcherStatus getStatus() const;                 // 获取观者当前状态
    virtual void applyDamage(double value) override; // 对观者重载applyDamage
    void changeStatus(WatcherStatus status);         // 切换观者状态
    int getStatusChangeTime() const;                 // 获取观者切换次数
    virtual void initialBattle() override;
};
} // namespace game::core

#endif // WATCHER_H
