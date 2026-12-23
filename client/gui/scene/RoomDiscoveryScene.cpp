// RoomDiscoveryScene.cpp
// rebuildRoomList()、rebuildRightPanel()、updateReconnectPromptOverlay() 及 refresh() 衔接逻辑由 Antigravity (Gemini) 辅助生成，经人工审核无误后使用（详见 docs/ai-records/009-dev-chat-transcript.md）

#include "gui/scene/RoomDiscoveryScene.h"

#include <algorithm>
#include <array>
#include <string>
#include <vector>

#include "gui/component/AdventureUIHelper.h"

namespace game::client {

bool RoomDiscoveryScene::init() {
    if (!BaseScene::init()) {
        return false;
    }

    const auto visibleSize = cocos2d::Director::getInstance()->getVisibleSize();
    const float w = visibleSize.width;
    const float h = visibleSize.height;

    ui_helper::addBackground(
        this,
        "assets/background/Fantasy_VN_Backgrounds_PNG_v1.0/Fantasy_VN_Backgrounds_PNG/05_ancient_library_night.png",
        cocos2d::Color4B(16, 20, 32, 255),
        160
    );

    // 顶部栏
    auto* topBar = ui_helper::createBorderedPanel(
        cocos2d::Size(w - 48.0f, 68.0f),
        cocos2d::Color4F(0.08f, 0.10f, 0.17f, 0.94f),
        cocos2d::Color4F(0.72f, 0.58f, 0.28f, 0.90f),
        2.0f
    );
    topBar->setPosition(24.0f, h - 86.0f);
    this->addChild(topBar, 5);

    auto* titleLbl = cocos2d::Label::createWithSystemFont("联机大厅 · 房间发现", ui_helper::defaultFont(), 30.0f);
    titleLbl->setAnchorPoint(cocos2d::Vec2(0.0f, 0.5f));
    titleLbl->setColor(cocos2d::Color3B(248, 224, 160));
    titleLbl->setPosition(48.0f, h - 52.0f);
    this->addChild(titleLbl, 10);

    accountStatusLabel = cocos2d::Label::createWithSystemFont("", ui_helper::defaultFont(), 16.0f);
    accountStatusLabel->setAnchorPoint(cocos2d::Vec2(0.0f, 0.5f));
    accountStatusLabel->setColor(cocos2d::Color3B(180, 210, 235));
    accountStatusLabel->setPosition(365.0f, h - 52.0f);
    this->addChild(accountStatusLabel, 10);

    auto* refreshBtn = ui_helper::createButton(
        "刷新房间",
        cocos2d::Size(130.0f, 42.0f),
        cocos2d::Color4F(0.18f, 0.34f, 0.52f, 0.96f),
        cocos2d::Color4F(0.56f, 0.78f, 0.98f, 0.95f),
        17.0f,
        [this]() {
            if (scene != nullptr) {
                scene->getRoomDiscoveryViewModel().refreshRooms();
            }
        }
    );
    refreshBtn->setPosition(cocos2d::Vec2(w - 266.0f, h - 52.0f));
    this->addChild(refreshBtn, 10);

    auto* backBtn = ui_helper::createButton(
        "返回主菜单",
        cocos2d::Size(140.0f, 42.0f),
        cocos2d::Color4F(0.38f, 0.20f, 0.20f, 0.96f),
        cocos2d::Color4F(0.84f, 0.45f, 0.42f, 0.95f),
        17.0f,
        [this]() {
            if (scene != nullptr) {
                scene->showMainMenu();
            }
        }
    );
    backBtn->setPosition(cocos2d::Vec2(w - 114.0f, h - 52.0f));
    this->addChild(backBtn, 10);

    // 左侧面板：搜索栏 + 房间列表 + 状态栏
    const float leftX = 24.0f;
    const float panelY = 26.0f;
    const float panelH = 588.0f;
    const float leftW = 756.0f;

    auto* leftPanel = ui_helper::createBorderedPanel(
        cocos2d::Size(leftW, panelH),
        cocos2d::Color4F(0.09f, 0.11f, 0.18f, 0.92f),
        cocos2d::Color4F(0.45f, 0.52f, 0.68f, 0.85f),
        2.0f
    );
    leftPanel->setPosition(leftX, panelY);
    this->addChild(leftPanel, 4);

    // 搜索 / 直接加入栏
    const float searchY = panelY + panelH - 42.0f;
    auto* searchBorder = ui_helper::createBorderedPanel(
        cocos2d::Size(386.0f, 38.0f),
        cocos2d::Color4F(0.06f, 0.08f, 0.13f, 0.96f),
        cocos2d::Color4F(0.48f, 0.56f, 0.72f, 0.92f),
        1.5f
    );
    searchBorder->setPosition(leftX + 20.0f, searchY - 19.0f);
    this->addChild(searchBorder, 5);

    searchBox = cocos2d::ui::EditBox::create(cocos2d::Size(372.0f, 34.0f), "");
    if (searchBox != nullptr) {
        searchBox->setAnchorPoint(cocos2d::Vec2(0.5f, 0.5f));
        searchBox->setPosition(cocos2d::Vec2(leftX + 213.0f, searchY));
        searchBox->setFont(ui_helper::defaultFont().c_str(), 16);
        searchBox->setFontColor(cocos2d::Color3B(240, 242, 248));
        searchBox->setPlaceholderFont(ui_helper::defaultFont().c_str(), 15);
        searchBox->setPlaceholderFontColor(cocos2d::Color3B(145, 152, 170));
        searchBox->setPlaceHolder("输入房间号筛选或直接加入");
        searchBox->setMaxLength(16);
        searchBox->setInputMode(cocos2d::ui::EditBox::InputMode::SINGLE_LINE);
        searchBox->setReturnType(cocos2d::ui::EditBox::KeyboardReturnType::SEARCH);
        this->addChild(searchBox, 8);
    }

    auto* filterBtn = ui_helper::createButton(
        "筛选",
        cocos2d::Size(86.0f, 38.0f),
        cocos2d::Color4F(0.20f, 0.30f, 0.44f, 0.95f),
        cocos2d::Color4F(0.55f, 0.72f, 0.92f, 0.95f),
        16.0f,
        [this]() {
            if (scene != nullptr && searchBox != nullptr) {
                const char* txt = searchBox->getText();
                scene->getRoomDiscoveryViewModel().setFilterKeyword(txt != nullptr ? txt : "");
            }
        }
    );
    filterBtn->setPosition(cocos2d::Vec2(leftX + 462.0f, searchY));
    this->addChild(filterBtn, 8);

    auto* clearBtn = ui_helper::createButton(
        "清空",
        cocos2d::Size(80.0f, 38.0f),
        cocos2d::Color4F(0.22f, 0.24f, 0.32f, 0.95f),
        cocos2d::Color4F(0.56f, 0.60f, 0.72f, 0.90f),
        16.0f,
        [this]() {
            if (searchBox != nullptr) {
                searchBox->setText("");
            }
            if (scene != nullptr) {
                scene->getRoomDiscoveryViewModel().setFilterKeyword("");
            }
        }
    );
    clearBtn->setPosition(cocos2d::Vec2(leftX + 554.0f, searchY));
    this->addChild(clearBtn, 8);

    auto* directJoinBtn = ui_helper::createButton(
        "直接加入",
        cocos2d::Size(116.0f, 38.0f),
        cocos2d::Color4F(0.20f, 0.42f, 0.28f, 0.96f),
        cocos2d::Color4F(0.50f, 0.85f, 0.58f, 0.95f),
        16.0f,
        [this]() {
            if (scene != nullptr && searchBox != nullptr) {
                const char* txt = searchBox->getText();
                const std::string roomId = txt != nullptr ? txt : "";
                if (!roomId.empty()) {
                    scene->joinRemoteRoom(roomId);
                }
                else {
                    ui_helper::showToast(this, "请先在输入框中填写房间号");
                }
            }
        }
    );
    directJoinBtn->setPosition(cocos2d::Vec2(leftX + 668.0f, searchY));
    this->addChild(directJoinBtn, 8);

    roomListContainer = cocos2d::Node::create();
    this->addChild(roomListContainer, 8);

    statusLabel = cocos2d::Label::createWithSystemFont("", ui_helper::defaultFont(), 15.0f);
    statusLabel->setAnchorPoint(cocos2d::Vec2(0.0f, 0.5f));
    statusLabel->setColor(cocos2d::Color3B(232, 212, 148));
    statusLabel->setPosition(leftX + 22.0f, panelY + 24.0f);
    this->addChild(statusLabel, 10);

    // 右侧面板：角色选择 + 房间操作 / 等待状态
    const float rightX = leftX + leftW + 20.0f;
    const float rightW = w - rightX - 24.0f;

    auto* rightPanel = ui_helper::createBorderedPanel(
        cocos2d::Size(rightW, panelH),
        cocos2d::Color4F(0.09f, 0.11f, 0.18f, 0.92f),
        cocos2d::Color4F(0.68f, 0.56f, 0.28f, 0.88f),
        2.0f
    );
    rightPanel->setPosition(rightX, panelY);
    this->addChild(rightPanel, 4);

    rightContentContainer = cocos2d::Node::create();
    this->addChild(rightContentContainer, 8);

    return true;
}

void RoomDiscoveryScene::rebuildRoomList() {
    if (roomListContainer == nullptr || scene == nullptr) {
        return;
    }
    roomListContainer->removeAllChildren();

    const auto& vm = scene->getRoomDiscoveryViewModel();
    const std::vector<std::string> filtered = vm.getFilteredRooms();
    const std::string selectedRoom = vm.getSelectedRoomID();
    const bool inWaitingRoom = (vm.getCurrentRoomStatus() == RoomStatus::WAITING);

    const float listX = 44.0f;
    const float listY = 74.0f;
    const float listW = 716.0f;
    const float listH = 468.0f;

    auto* listBg = ui_helper::createBorderedPanel(
        cocos2d::Size(listW, listH),
        cocos2d::Color4F(0.06f, 0.08f, 0.13f, 0.90f),
        cocos2d::Color4F(0.30f, 0.36f, 0.48f, 0.75f),
        1.5f
    );
    listBg->setPosition(listX, listY);
    roomListContainer->addChild(listBg, 0);

    if (filtered.empty()) {
        const std::string emptyMsg = vm.getRooms().empty()
            ? "暂无等待中的联机房间\n\n点击右上角「刷新房间」，或在右侧选择角色后点击「创建房间」"
            : "没有匹配当前筛选条件的房间";
        auto* emptyLbl = cocos2d::Label::createWithSystemFont(emptyMsg, ui_helper::defaultFont(), 18.0f);
        emptyLbl->setColor(cocos2d::Color3B(168, 178, 198));
        emptyLbl->setDimensions(listW - 80.0f, 160.0f);
        emptyLbl->setHorizontalAlignment(cocos2d::TextHAlignment::CENTER);
        emptyLbl->setVerticalAlignment(cocos2d::TextVAlignment::CENTER);
        emptyLbl->setPosition(listX + listW * 0.5f, listY + listH * 0.5f);
        roomListContainer->addChild(emptyLbl, 2);
        return;
    }

    auto* scrollView = cocos2d::ui::ScrollView::create();
    scrollView->setDirection(cocos2d::ui::ScrollView::Direction::VERTICAL);
    scrollView->setBounceEnabled(true);
    scrollView->setScrollBarEnabled(true);
    scrollView->setContentSize(cocos2d::Size(listW - 12.0f, listH - 12.0f));
    scrollView->setPosition(cocos2d::Vec2(listX + 6.0f, listY + 6.0f));

    const float rowW = listW - 32.0f;
    const float rowH = 74.0f;
    const float rowGap = 12.0f;
    const float innerW = scrollView->getContentSize().width;
    const float contentH = std::max(
        scrollView->getContentSize().height,
        static_cast<float>(filtered.size()) * (rowH + rowGap) + 12.0f
    );
    scrollView->setInnerContainerSize(cocos2d::Size(innerW, contentH));

    for (std::size_t i = 0; i < filtered.size(); ++i) {
        const std::string& roomId = filtered[i];
        const bool isSelected = (roomId == selectedRoom);
        const float rowY = contentH - 10.0f - (static_cast<float>(i) + 0.5f) * rowH - static_cast<float>(i) * rowGap;

        auto* row = cocos2d::ui::Layout::create();
        row->setContentSize(cocos2d::Size(rowW, rowH));
        row->setAnchorPoint(cocos2d::Vec2(0.5f, 0.5f));
        row->setPosition(cocos2d::Vec2(innerW * 0.5f, rowY));
        row->setTouchEnabled(true);

        const cocos2d::Color4F fill = isSelected
            ? cocos2d::Color4F(0.18f, 0.25f, 0.38f, 0.96f)
            : cocos2d::Color4F(0.12f, 0.15f, 0.23f, 0.94f);
        const cocos2d::Color4F border = isSelected
            ? cocos2d::Color4F(0.95f, 0.78f, 0.32f, 1.0f)
            : cocos2d::Color4F(0.40f, 0.46f, 0.60f, 0.85f);

        row->addChild(ui_helper::createBorderedPanel(cocos2d::Size(rowW, rowH), fill, border, isSelected ? 2.5f : 1.5f), 0);

        auto* idLbl = cocos2d::Label::createWithSystemFont("房间号：" + roomId, ui_helper::defaultFont(), 22.0f);
        idLbl->setAnchorPoint(cocos2d::Vec2(0.0f, 0.5f));
        idLbl->setColor(isSelected ? cocos2d::Color3B(255, 226, 145) : cocos2d::Color3B(235, 240, 248));
        idLbl->setPosition(22.0f, rowH * 0.64f);
        row->addChild(idLbl, 2);

        auto* stateLbl = cocos2d::Label::createWithSystemFont("状态：等待队友加入（1/2）", ui_helper::defaultFont(), 15.0f);
        stateLbl->setAnchorPoint(cocos2d::Vec2(0.0f, 0.5f));
        stateLbl->setColor(cocos2d::Color3B(160, 218, 180));
        stateLbl->setPosition(22.0f, rowH * 0.28f);
        row->addChild(stateLbl, 2);

        row->addTouchEventListener([this, roomId](cocos2d::Ref*, cocos2d::ui::Widget::TouchEventType type) {
            if (type == cocos2d::ui::Widget::TouchEventType::ENDED && scene != nullptr) {
                ui_helper::playClickSound();
                scene->getRoomDiscoveryViewModel().selectRoom(roomId);
            }
        });

        if (!inWaitingRoom) {
            auto* joinBtn = ui_helper::createButton(
                "加入房间",
                cocos2d::Size(116.0f, 40.0f),
                cocos2d::Color4F(0.18f, 0.38f, 0.58f, 0.96f),
                cocos2d::Color4F(0.56f, 0.78f, 0.98f, 0.95f),
                16.0f,
                [this, roomId]() {
                    if (scene != nullptr) {
                        scene->joinRemoteRoom(roomId);
                    }
                }
            );
            joinBtn->setPosition(cocos2d::Vec2(rowW - 76.0f, rowH * 0.5f));
            row->addChild(joinBtn, 3);
        }

        scrollView->addChild(row);
    }

    auto* mouseListener = cocos2d::EventListenerMouse::create();
    mouseListener->onMouseScroll = [scrollView](cocos2d::Event* event) {
        auto* mouseEvent = static_cast<cocos2d::EventMouse*>(event);
        auto* inner = scrollView->getInnerContainer();
        const float scrollH = scrollView->getContentSize().height;
        const float innerH = inner->getContentSize().height;
        if (innerH <= scrollH) {
            return;
        }
        const float maxOffset = innerH - scrollH;
        const float nextY = std::clamp(inner->getPositionY() + mouseEvent->getScrollY() * 48.0f, -maxOffset, 0.0f);
        inner->setPositionY(nextY);
    };
    scrollView->getEventDispatcher()->addEventListenerWithSceneGraphPriority(mouseListener, scrollView);

    roomListContainer->addChild(scrollView, 2);
}

void RoomDiscoveryScene::rebuildRightPanel() {
    if (rightContentContainer == nullptr || context == nullptr || scene == nullptr) {
        return;
    }
    rightContentContainer->removeAllChildren();

    const auto visibleSize = cocos2d::Director::getInstance()->getVisibleSize();
    const float rightX = 800.0f;
    const float rightW = visibleSize.width - rightX - 24.0f;
    const float rightCx = rightX + rightW * 0.5f;
    const float panelY = 26.0f;
    const float panelH = 588.0f;

    const auto& vm = scene->getRoomDiscoveryViewModel();
    const int selectedCharID = vm.getSelectedCharacterID();
    const bool inWaitingRoom = (vm.getCurrentRoomStatus() == RoomStatus::WAITING);

    auto* headerLbl = cocos2d::Label::createWithSystemFont("选择出战角色", ui_helper::defaultFont(), 22.0f);
    headerLbl->setColor(cocos2d::Color3B(245, 220, 155));
    headerLbl->setPosition(rightCx, panelY + panelH - 34.0f);
    rightContentContainer->addChild(headerLbl, 2);

    const auto& db = context->getDatabase();
    const std::array<int, 4> playerIDs = {1, 2, 3, 4};
    const float cardW = 192.0f;
    const float cardH = 152.0f;
    const float gapX = 16.0f;
    const float gapY = 14.0f;
    const float gridLeft = rightCx - cardW * 0.5f - gapX * 0.5f;
    const float topRowY = panelY + panelH - 144.0f;

    for (std::size_t i = 0; i < playerIDs.size(); ++i) {
        const int pid = playerIDs[i];
        const auto& pDef = db.getPlayerDefinition(pid);
        const bool isSelected = (pid == selectedCharID);
        const int col = static_cast<int>(i % 2);
        const int row = static_cast<int>(i / 2);

        const float cx = gridLeft + static_cast<float>(col) * (cardW + gapX);
        const float cy = topRowY - static_cast<float>(row) * (cardH + gapY);

        auto* card = cocos2d::ui::Layout::create();
        card->setContentSize(cocos2d::Size(cardW, cardH));
        card->setAnchorPoint(cocos2d::Vec2(0.5f, 0.5f));
        card->setPosition(cocos2d::Vec2(cx, cy));
        card->setTouchEnabled(!inWaitingRoom);

        const cocos2d::Color4F fill = isSelected
            ? cocos2d::Color4F(0.18f, 0.25f, 0.38f, 0.96f)
            : cocos2d::Color4F(0.12f, 0.14f, 0.22f, 0.92f);
        const cocos2d::Color4F border = isSelected
            ? cocos2d::Color4F(0.96f, 0.80f, 0.32f, 1.0f)
            : cocos2d::Color4F(0.40f, 0.46f, 0.60f, 0.85f);
        card->addChild(ui_helper::createBorderedPanel(cocos2d::Size(cardW, cardH), fill, border, isSelected ? 3.0f : 1.5f), 0);

        const std::string portraitPath = ui_helper::resolveAssetPath(pDef.asset);
        if (!portraitPath.empty()) {
            if (auto* portrait = cocos2d::Sprite::create(portraitPath)) {
                const auto psz = portrait->getContentSize();
                if (psz.width > 0.0f && psz.height > 0.0f) {
                    portrait->setScale(std::min(88.0f / psz.width, 76.0f / psz.height));
                }
                portrait->setPosition(cardW * 0.5f, cardH - 50.0f);
                card->addChild(portrait, 1);
            }
        }

        auto* nameLbl = cocos2d::Label::createWithSystemFont(pDef.chinese_name, ui_helper::defaultFont(), 18.0f);
        nameLbl->setColor(isSelected ? cocos2d::Color3B(255, 226, 145) : cocos2d::Color3B(235, 238, 245));
        nameLbl->setPosition(cardW * 0.5f, 44.0f);
        card->addChild(nameLbl, 2);

        auto* hpLbl = cocos2d::Label::createWithSystemFont(
            "HP " + std::to_string(pDef.max_hp) + "  |  能量 " + std::to_string(pDef.base_energy),
            ui_helper::defaultFont(),
            13.0f
        );
        hpLbl->setColor(cocos2d::Color3B(165, 220, 185));
        hpLbl->setPosition(cardW * 0.5f, 20.0f);
        card->addChild(hpLbl, 2);

        card->addTouchEventListener([this, pid](cocos2d::Ref*, cocos2d::ui::Widget::TouchEventType type) {
            if (type == cocos2d::ui::Widget::TouchEventType::ENDED && scene != nullptr) {
                ui_helper::playClickSound();
                scene->getRoomDiscoveryViewModel().selectCharacter(pid);
            }
        });

        rightContentContainer->addChild(card, 2);
    }

    if (inWaitingRoom) {
        const float boxW = rightW - 44.0f;
        const float boxH = 166.0f;
        auto* waitBox = ui_helper::createBorderedPanel(
            cocos2d::Size(boxW, boxH),
            cocos2d::Color4F(0.14f, 0.18f, 0.28f, 0.96f),
            cocos2d::Color4F(0.95f, 0.78f, 0.32f, 0.98f),
            2.5f
        );
        waitBox->setPosition(rightCx - boxW * 0.5f, panelY + 24.0f);
        rightContentContainer->addChild(waitBox, 1);

        auto* waitTitle = cocos2d::Label::createWithSystemFont("正在等待队友加入...", ui_helper::defaultFont(), 20.0f);
        waitTitle->setColor(cocos2d::Color3B(255, 228, 145));
        waitTitle->setPosition(rightCx, panelY + 154.0f);
        rightContentContainer->addChild(waitTitle, 3);

        auto* roomLbl = cocos2d::Label::createWithSystemFont(
            "房间号：" + vm.getCurrentRoomID(),
            ui_helper::defaultFont(),
            26.0f
        );
        roomLbl->setColor(cocos2d::Color3B(155, 230, 185));
        roomLbl->setPosition(rightCx, panelY + 112.0f);
        rightContentContainer->addChild(roomLbl, 3);

        auto* leaveBtn = ui_helper::createButton(
            "离开房间",
            cocos2d::Size(boxW - 48.0f, 46.0f),
            cocos2d::Color4F(0.44f, 0.18f, 0.18f, 0.96f),
            cocos2d::Color4F(0.88f, 0.45f, 0.42f, 0.95f),
            18.0f,
            [this]() {
                if (scene != nullptr) {
                    scene->leaveRemoteRoom();
                }
            }
        );
        leaveBtn->setPosition(cocos2d::Vec2(rightCx, panelY + 56.0f));
        rightContentContainer->addChild(leaveBtn, 3);
    }
    else {
        const float btnW = rightW - 56.0f;
        auto* createBtn = ui_helper::createButton(
            "创建房间",
            cocos2d::Size(btnW, 52.0f),
            cocos2d::Color4F(0.20f, 0.44f, 0.28f, 0.96f),
            cocos2d::Color4F(0.54f, 0.88f, 0.60f, 0.95f),
            20.0f,
            [this]() {
                if (scene != nullptr) {
                    scene->createRemoteRoom();
                }
            }
        );
        createBtn->setPosition(cocos2d::Vec2(rightCx, panelY + 116.0f));
        rightContentContainer->addChild(createBtn, 3);

        auto* joinSelBtn = ui_helper::createButton(
            "加入选中房间",
            cocos2d::Size(btnW, 48.0f),
            cocos2d::Color4F(0.18f, 0.34f, 0.56f, 0.96f),
            cocos2d::Color4F(0.56f, 0.78f, 0.98f, 0.95f),
            18.0f,
            [this]() {
                if (scene != nullptr) {
                    const std::string target = scene->getRoomDiscoveryViewModel().getSelectedRoomID();
                    if (target.empty()) {
                        ui_helper::showToast(this, "请先在左侧列表选择一个房间");
                        return;
                    }
                    scene->joinRemoteRoom(target);
                }
            }
        );
        joinSelBtn->setPosition(cocos2d::Vec2(rightCx, panelY + 54.0f));
        rightContentContainer->addChild(joinSelBtn, 3);
    }
}

void RoomDiscoveryScene::updateReconnectPromptOverlay() {
    if (reconnectModalOverlay != nullptr) {
        reconnectModalOverlay->removeFromParent();
        reconnectModalOverlay = nullptr;
    }
    if (scene == nullptr) {
        return;
    }
    auto& vm = scene->getRoomDiscoveryViewModel();
    const std::string closedNotice = vm.consumeRoomClosedNotice();
    if (!closedNotice.empty()) {
        ui_helper::showToast(this, closedNotice);
    }
    if (!vm.hasReconnectPrompt()) {
        return;
    }

    const auto visibleSize = cocos2d::Director::getInstance()->getVisibleSize();
    auto* overlay = cocos2d::ui::Layout::create();
    overlay->setContentSize(visibleSize);
    overlay->setBackGroundColorType(cocos2d::ui::Layout::BackGroundColorType::SOLID);
    overlay->setBackGroundColor(cocos2d::Color3B(8, 10, 18));
    overlay->setBackGroundColorOpacity(185);
    overlay->setTouchEnabled(true);
    overlay->setSwallowTouches(true);
    this->addChild(overlay, 500);
    reconnectModalOverlay = overlay;

    const float modalW = 540.0f;
    const float modalH = 264.0f;
    const float cx = visibleSize.width * 0.5f;
    const float cy = visibleSize.height * 0.5f;

    auto* panel = ui_helper::createBorderedPanel(
        cocos2d::Size(modalW, modalH),
        cocos2d::Color4F(0.10f, 0.13f, 0.21f, 0.98f),
        cocos2d::Color4F(0.95f, 0.78f, 0.32f, 0.98f),
        2.5f
    );
    panel->setPosition(cx - modalW * 0.5f, cy - modalH * 0.5f);
    overlay->addChild(panel, 1);

    auto* titleLbl = cocos2d::Label::createWithSystemFont(
        "检测到未完成的联机房间",
        ui_helper::defaultFont(),
        26.0f
    );
    titleLbl->setColor(cocos2d::Color3B(248, 224, 155));
    titleLbl->setPosition(cx, cy + 84.0f);
    overlay->addChild(titleLbl, 2);

    const std::string bodyText =
        "房间号：" + vm.getReconnectPromptRoomID() +
        "\n是否返回暂停的对局继续游戏？\n选择「否」将退出原房间，之后可自由加入或创建其他房间。";
    auto* bodyLbl = cocos2d::Label::createWithSystemFont(
        bodyText,
        ui_helper::defaultFont(),
        17.0f
    );
    bodyLbl->setColor(cocos2d::Color3B(215, 222, 236));
    bodyLbl->setDimensions(modalW - 56.0f, 110.0f);
    bodyLbl->setHorizontalAlignment(cocos2d::TextHAlignment::CENTER);
    bodyLbl->setVerticalAlignment(cocos2d::TextVAlignment::CENTER);
    bodyLbl->setPosition(cx, cy + 10.0f);
    overlay->addChild(bodyLbl, 2);

    auto* yesBtn = ui_helper::createButton(
        "是，返回对局",
        cocos2d::Size(200.0f, 46.0f),
        cocos2d::Color4F(0.20f, 0.44f, 0.28f, 0.96f),
        cocos2d::Color4F(0.54f, 0.88f, 0.60f, 0.95f),
        18.0f,
        [this]() {
            if (scene != nullptr) {
                scene->acceptReconnect();
            }
        }
    );
    yesBtn->setPosition(cocos2d::Vec2(cx - 118.0f, cy - 82.0f));
    overlay->addChild(yesBtn, 3);

    auto* noBtn = ui_helper::createButton(
        "否，退出原房间",
        cocos2d::Size(200.0f, 46.0f),
        cocos2d::Color4F(0.42f, 0.20f, 0.20f, 0.96f),
        cocos2d::Color4F(0.86f, 0.45f, 0.42f, 0.95f),
        18.0f,
        [this]() {
            if (scene != nullptr) {
                scene->declineReconnect();
            }
        }
    );
    noBtn->setPosition(cocos2d::Vec2(cx + 118.0f, cy - 82.0f));
    overlay->addChild(noBtn, 3);
}

void RoomDiscoveryScene::onEnter() {
    BaseScene::onEnter();
    ui_helper::ensureMenuMusic();
}

void RoomDiscoveryScene::onExit() {
    if (scene != nullptr) {
        const auto status = scene->getRoomDiscoveryViewModel().getCurrentRoomStatus();
        if (status == RoomStatus::PLAYING || status == RoomStatus::PAUSED) {
            ui_helper::stopMenuMusic();
        }
    }
    BaseScene::onExit();
}

void RoomDiscoveryScene::refresh() {
    if (scene == nullptr) {
        return;
    }
    auto& vm = scene->getRoomDiscoveryViewModel();
    const std::string closedNotice = vm.consumeRoomClosedNotice();
    if (!closedNotice.empty()) {
        ui_helper::showToast(this, closedNotice);
    }

    if (accountStatusLabel != nullptr) {
        if (vm.isLoggedIn()) {
            accountStatusLabel->setString("账号状态：已登录（可联机）");
            accountStatusLabel->setColor(cocos2d::Color3B(155, 225, 175));
        }
        else {
            accountStatusLabel->setString("账号状态：游客模式（仅可浏览，创建/加入需登录）");
            accountStatusLabel->setColor(cocos2d::Color3B(240, 195, 120));
        }
    }

    if (statusLabel != nullptr) {
        statusLabel->setString(vm.getStatusMessage());
    }

    rebuildRoomList();
    rebuildRightPanel();
    updateReconnectPromptOverlay();
}

} // namespace game::client
