// GameContext.h

#ifndef GAME_CONTEXT_H
#define GAME_CONTEXT_H

#include <memory>

#include "GameSession.h"
#include "LocalGameSession.h"
#include "data/GameDatabase.h"

namespace game::client {
class GameContext {
private:
    core::GameDatabase database;
    std::unique_ptr<game::client::GameSession> session;

public:
    GameContext() = default;
    GameContext(const GameContext&) = delete;
    GameContext& operator=(const GameContext&) = delete;
    void startLocalGame(int playerID) {
        session = std::make_unique<LocalGameSession>(database, playerID);
    }

    void exitGame() {
        session.reset();
    }

    bool hasSession() const {
        return session != nullptr;
    }

    GameSession& getSession() {
        return *session;
    }

    const core::GameDatabase& getDatabase() const {
        return database;
    }

    LocalGameSession& getLocalSession() {
        return dynamic_cast<LocalGameSession&>(*session);
    }
};
} // namespace game::client

#endif