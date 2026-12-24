// AdventureViewModel.h
// 开发者已调整基类，Codex 同步更新 ObservableObject 头文件引用（AI-010）。

#ifndef ADVENTURE_VIEWMODEL_H
#define ADVENTURE_VIEWMODEL_H

#include <algorithm>
#include <iterator>
#include <utility>
#include <vector>

#include "ObservableObject.h"
#include "adventure/MapNode.h"
#include "card/Card.h"
#include "state/EventState.h"
#include "state/MapNodeState.h"
#include "state/RelicState.h"
#include "adventure/Adventure.h"
#include "data/GameDatabase.h"
#include "state/CardState.h"
#include "state/PlayerState.h"

namespace game::client {
class AdventureViewModel: public ObservableObject {
private:
    core::Adventure& adventure;
    const core::GameDatabase& database;

public:
    AdventureViewModel(core::Adventure& adventure, const core::GameDatabase& database)
        : adventure(adventure),
          database(database) {
    }

    core::AdventureState getState() const {
        return adventure.getState();
    }

    PlayerState getPlayerState() const {
        return PlayerState(adventure.getPlayer());
    }

    std::vector<CardState> getDeck() const {
        std::vector<CardState> cards;
        std::transform(
            adventure.getPlayer().getMasterDeck().begin(),
            adventure.getPlayer().getMasterDeck().end(),
            std::back_inserter(cards),
            [](const auto& card) {
                return CardState(card);
            }
        );
        return cards;
    }

    std::vector<RelicState> getRelics() const {
        std::vector<RelicState> relics;
        std::transform(
            adventure.getPlayer().getRelics().begin(),
            adventure.getPlayer().getRelics().end(),
            std::back_inserter(relics),
            [](const auto& relic) {
                return RelicState(relic);
            }
        );
        return relics;
    }

    std::vector<MapNodeState> getMapState() const {
        std::vector<MapNodeState> mapNodes;
        const auto available = adventure.getAvailableNodes();
        const auto current = adventure.getCurrentNodeID();
        std::transform(
            adventure.getMap().begin(),
            adventure.getMap().end(),
            std::back_inserter(mapNodes),
            [current, &available](const core::MapNode& mapNode) {
                return MapNodeState(
                    mapNode,
                    std::find(
                        available.begin(),
                        available.end(),
                        mapNode.getID()
                    ) != available.end(),
                    current == mapNode.getID()
                );
            }
        );
        return mapNodes;
    }

    void selectNode(int nodeID){
        adventure.selectNode(nodeID);
        notifyChange();
    }

    EventState getEventState() const{
        return EventState(*adventure.getEvent());
    }

    void selectOption(int optionIndex, int cardIndex = -1){
        adventure.selectOption(optionIndex, cardIndex);
        notifyChange();
    }

    std::vector<CardState> getRewards() const{
        std::vector<CardState> cards;
        std::transform(
            adventure.getRewardCards().begin(),
            adventure.getRewardCards().end(),
            std::back_inserter(cards),
            [this](int id) {
                return CardState(core::CardInstance(database.getCardDefinition(id)));
            }
        );
        return cards;
    }

    void selectReward(int index){
        adventure.selectReward(index);
        notifyChange();
    }

    void skipReward(){
        adventure.skipReward();
        notifyChange();
    }

    std::vector<std::pair<int, CardState>> getUpgradeableCards() const{
        std::vector<std::pair<int, CardState>> cards;
        for(int i=0;i<static_cast<int>(adventure.getPlayer().getMasterDeck().size());i++){
            if(const auto& card = adventure.getPlayer().getMasterDeck()[i]; card.canUpgrade()){
                cards.push_back(std::make_pair(i, CardState(card)));
            }
        }
        return cards;
    }
};
} // namespace game::client

#endif
