// GameSession.h

#ifndef GAME_SESSION_H
#define GAME_SESSION_H

#include "BattleViewModel.h"

namespace game::client {
class GameSession {
public:
    virtual ~GameSession() = default;
    virtual BattleViewModel& getBattleViewModel() = 0;
};
} // namespace game::client

#endif // GAME_SESSION_H
