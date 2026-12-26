// Adventure.h

#ifndef ADVENTURE_H
#define ADVENTURE_H

#include <memory>
#include <optional>
#include <vector>

#include "adventure/Encounter.h"
#include "adventure/Event.h"
#include "adventure/MapNode.h"
#include "battle/Battle.h"
#include "data/GameDatabase.h"
#include "entity/Player.h"

namespace game::core {
enum class AdventureState {
    MAP,
    BATTLE,
    EVENT,
    REWARD,
    WIN,
    LOSE
};

class Adventure {
private:
    const GameDatabase& database;
    std::unique_ptr<Player> player;
    std::vector<MapNode> map;
    int currentNodeID = -1;
    std::optional<Battle> battle;
    std::optional<Event> event;
    EncounterType encounterType = EncounterType::NORMAL;
    std::vector<int> rewardCards;
    AdventureState state = AdventureState::MAP;
    void startBattle(int encounterID);
    void startEvent(int eventID);
    void checkBattleResult();
    void generateRandomMap();

public:
    Adventure(const GameDatabase& database, int playerID, bool randomMap = true);
    std::vector<int> getAvailableNodes() const;
    void selectNode(int nodeID);
    bool playCard(int cardIndex, int targetIndex = -1);
    bool discardCard(int cardIndex);
    bool endTurn();
    void selectOption(int optionIndex, int cardIndex = -1);
    void selectReward(int index);
    AdventureState getState() const;
    void skipReward();
    const Player& getPlayer() const;
    const std::vector<MapNode>& getMap() const;
    int getCurrentNodeID() const;
    const Battle* getBattle() const;
    const Event* getEvent() const;
    const std::vector<int>& getRewardCards() const;
    EncounterType getEncounterType() const;
};
} // namespace game::core

#endif // ADVENTURE_H
