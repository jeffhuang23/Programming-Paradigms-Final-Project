// Silent.h

#ifndef SILENT_H
#define SILENT_H

#include "entity/Player.h"

namespace game::core {
class Silent : public Player {
private:
    int infiniteBlade = 0;

public:
    Silent(const PlayerDefinition& definition, const GameDatabase& database) : Player(definition, database) {
    }

    virtual void roundBegin() override;
    virtual int getPoisonBonus() const override; // 重载函数，静默猎手额外有一层中毒
    virtual void initialBattle() override;
    void applyInfiniteBlade(int value); // 将 value 累加至 infiniteBlade
    int getInfiniteBlade() const;
};
} // namespace game::core

#endif // SILENT_H
