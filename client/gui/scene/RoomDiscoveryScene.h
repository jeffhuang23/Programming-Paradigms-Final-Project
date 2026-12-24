// RoomDiscoveryScene.h
// Codex 补充大厅界面状态及列表、提示相关声明（AI-010）。

#ifndef ROOM_DISCOVERY_SCENE_H
#define ROOM_DISCOVERY_SCENE_H

#include <string>
#include <vector>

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

    std::vector<std::string> rooms;
    std::string filterKeyword;
    std::string selectedRoomID;
    int selectedCharacterID = 1;
    bool roomsLoaded = false;

    bool refreshRooms(bool silent = false);
    void setFilterKeyword(const std::string& keyword);
    RemoteGameSession* ensureRemoteSession();
    void joinRoom(const std::string& roomID);
    void updateRoomMessage(RemoteGameSession& remote, RoomNotice notice);
    void rebuildRoomList();
    void rebuildRightPanel();
    void updateReconnectPromptOverlay(RoomNotice notice);

public:
    CREATE_FUNC(RoomDiscoveryScene);

    bool init() override;
    void onEnter() override;
    void onExit() override;
    void refresh() override;
};

} // namespace game::client

#endif
