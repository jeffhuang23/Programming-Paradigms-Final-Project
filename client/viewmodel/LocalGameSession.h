// LocalGameSession.h

#ifndef LOCAL_GAME_SESSION_H
#define LOCAL_GAME_SESSION_H

#include "adventure/Adventure.h"
#include "AdventureViewModel.h"
#include "GameSession.h"
#include "LocalBattleViewModel.h"

namespace game::client {
class LocalGameSession : public GameSession {
private:
    core::Adventure adventure;
    AdventureViewModel adventureVM;
    LocalBattleViewModel battleVM;

public:
    LocalGameSession(const core::GameDatabase& database, int playerID)
        : adventure(database, playerID),
          adventureVM(adventure, database),
          battleVM(adventure) {
    }

    AdventureViewModel& getAdventureViewModel() {
        return adventureVM;
    }

    virtual BattleViewModel& getBattleViewModel() override {
        return battleVM;
    }

    LocalGameSession(const LocalGameSession&) = delete;
    LocalGameSession& operator=(const LocalGameSession&) = delete;
};
}

#endif // LOCAL_GAME_SESSION_H
