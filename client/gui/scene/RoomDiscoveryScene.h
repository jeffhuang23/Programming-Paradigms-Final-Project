// RoomDiscoveryScene.h

#ifndef ROOM_DISCOVERY_SCENE_H
#define ROOM_DISCOVERY_SCENE_H

#include "gui/scene/BaseScene.h"
#include "ui/CocosGUI.h"

namespace game::client {

class RoomDiscoveryScene : public BaseScene {
private:
    cocos2d::Label* accountStatusLabel = nullptr;
    cocos2d::ui::EditBox* searchBox = nullptr;
    cocos2d::Node* roomListContainer = nullptr;
    cocos2d::Label* statusLabel = nullptr;
    cocos2d::Node* rightContentContainer = nullptr;
    cocos2d::Node* reconnectModalOverlay = nullptr;

    void rebuildRoomList();
    void rebuildRightPanel();
    void updateReconnectPromptOverlay();

public:
    CREATE_FUNC(RoomDiscoveryScene);

    bool init() override;
    void onEnter() override;
    void onExit() override;
    void refresh() override;
};

} // namespace game::client

#endif
