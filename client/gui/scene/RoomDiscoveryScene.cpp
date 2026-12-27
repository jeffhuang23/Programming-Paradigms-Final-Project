// RoomDiscoveryScene.cpp

// 初版 rebuildRoomList()、rebuildRightPanel()、updateReconnectPromptOverlay() 及 refresh() 衔接逻辑由 Antigravity (Gemini) 辅助生成，经人工审核无误后使用（详见 docs/ai-records/009-dev-chat-transcript.md）

#include <algorithm>
#include <array>
#include <cctype>
#include <string>
#include <vector>

#include "gui/component/AdventureUIHelper.h"
#include "gui/scene/RoomDiscoveryScene.h"

namespace game::client {

namespace {

std::string trimCopy(const std::string& input) {
    std::size_t start = 0;
    while (start < input.size() && std::isspace(static_cast<unsigned char>(input[start]))) {
        ++start;
    }
    std::size_t end = input.size();
    while (end > start && std::isspace(static_cast<unsigned char>(input[end - 1]))) {
        --end;
    }
    return input.substr(start, end - start);
}

} // namespace

bool RoomDiscoveryScene::refreshRooms(bool silent) {
    roomsLoaded = true;
    auto fetched = context->getRooms();
    if (!context->getErrorMessage().empty()) {
        if (!silent) {
            statusLabel->setString(context->getErrorMessage());
        }
        return false;
    }
    const bool changed = rooms != fetched;
    rooms = std::move(fetched);
    if (std::find(rooms.begin(), rooms.end(), selectedRoomID) == rooms.end()) {
        selectedRoomID.clear();
    }
    if (!silent) {
        statusLabel->setString(rooms.empty() ? "当前暂无等待中的房间，你可以创建一个新房间" : "已刷新：发现 " + std::to_string(rooms.size()) + " 个可加入房间");
    }
    return changed;
}

void RoomDiscoveryScene::setFilterKeyword(const std::string& keyword) {
    const auto trimmed = trimCopy(keyword);
    if (filterKeyword != trimmed) {
        filterKeyword = trimmed;
        rebuildRoomList();
    }
}

RemoteGameSession* RoomDiscoveryScene::ensureRemoteSession() {
    if (!context->isLoggedIn()) {
        statusLabel->setString("游客模式无法使用联机房间，请返回登录页面登录账号");
        return nullptr;
    }
    auto* remote = scene->ensureRemoteSession();
    if (!remote) {
        statusLabel->setString("连接联机服务器失败，请稍后重试");
    }
    return remote;
}

void RoomDiscoveryScene::joinRoom(const std::string& roomID) {
    const auto target = trimCopy(roomID);
    if (target.empty()) {
        ui_helper::showToast(this, "请输入或选择一个房间号");
        return;
    }
    if (auto* remote = ensureRemoteSession()) {
        remote->joinRoom(target, selectedCharacterID);
    }
}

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
            if (refreshRooms()) {
                rebuildRoomList();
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
            if (searchBox != nullptr) {
                const char* txt = searchBox->getText();
                setFilterKeyword(txt != nullptr ? txt : "");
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
            setFilterKeyword("");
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
            if (searchBox != nullptr) {
                const char* txt = searchBox->getText();
                joinRoom(txt != nullptr ? txt : "");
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

    std::vector<std::string> filtered;
    for (const auto& room : rooms) {
        if (room.find(filterKeyword) != std::string::npos) {
            filtered.push_back(room);
        }
    }
    const auto* remote = context->getRemoteSession();
    const bool canJoin = !remote || (remote->getRoomID().empty() &&
                                     remote->getRoomOperation() == RoomOperation::NONE);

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
        const std::string emptyMsg = rooms.empty()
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
        const bool isSelected = (roomId == selectedRoomID);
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
                if (selectedRoomID != roomId) {
                    selectedRoomID = roomId;
                    rebuildRoomList();
                }
            }
        });

        if (canJoin) {
            auto* joinBtn = ui_helper::createButton(
                "加入房间",
                cocos2d::Size(116.0f, 40.0f),
                cocos2d::Color4F(0.18f, 0.38f, 0.58f, 0.96f),
                cocos2d::Color4F(0.56f, 0.78f, 0.98f, 0.95f),
                16.0f,
                [this, roomId]() {
                    if (scene != nullptr) {
                        joinRoom(roomId);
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

    const auto* remote = context->getRemoteSession();
    const bool inWaitingRoom = remote && remote->getRoomStatus() == RoomStatus::WAITING;
    const bool busy = remote && remote->getRoomOperation() != RoomOperation::NONE;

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
        const bool isSelected = (pid == selectedCharacterID);
        const int col = static_cast<int>(i % 2);
        const int row = static_cast<int>(i / 2);

        const float cx = gridLeft + static_cast<float>(col) * (cardW + gapX);
        const float cy = topRowY - static_cast<float>(row) * (cardH + gapY);

        auto* card = cocos2d::ui::Layout::create();
        card->setContentSize(cocos2d::Size(cardW, cardH));
        card->setAnchorPoint(cocos2d::Vec2(0.5f, 0.5f));
        card->setPosition(cocos2d::Vec2(cx, cy));
        card->setTouchEnabled(!inWaitingRoom && !busy);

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
                if (selectedCharacterID != pid) {
                    selectedCharacterID = pid;
                    rebuildRightPanel();
                }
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
            "房间号：" + remote->getRoomID(),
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
                if (auto* session = context->getRemoteSession()) {
                    session->leaveRoom();
                }
            }
        );
        leaveBtn->setEnabled(!busy);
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
                if (auto* session = ensureRemoteSession()) {
                    session->createRoom(selectedCharacterID);
                }
            }
        );
        createBtn->setEnabled(!busy);
        createBtn->setPosition(cocos2d::Vec2(rightCx, panelY + 116.0f));
        rightContentContainer->addChild(createBtn, 3);

        auto* joinSelBtn = ui_helper::createButton(
            "加入选中房间",
            cocos2d::Size(btnW, 48.0f),
            cocos2d::Color4F(0.18f, 0.34f, 0.56f, 0.96f),
            cocos2d::Color4F(0.56f, 0.78f, 0.98f, 0.95f),
            18.0f,
            [this]() {
                joinRoom(selectedRoomID);
            }
        );
        joinSelBtn->setEnabled(!busy);
        joinSelBtn->setPosition(cocos2d::Vec2(rightCx, panelY + 54.0f));
        rightContentContainer->addChild(joinSelBtn, 3);
    }
}

void RoomDiscoveryScene::updateReconnectPromptOverlay(RoomNotice notice) {
    if (reconnectModalOverlay != nullptr) {
        reconnectModalOverlay->removeFromParent();
        reconnectModalOverlay = nullptr;
    }
    if (scene == nullptr) {
        return;
    }
    const auto* remote = context->getRemoteSession();
    if (!remote || remote->getRoomOperation() != RoomOperation::AWAITING_RECONNECT) {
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

    const bool retry = notice == RoomNotice::LEAVE_UNCONFIRMED || notice == RoomNotice::SEND_FAILED;
    const std::string bodyText =
        "房间号：" + remote->getRoomID() +
        (retry ? "\n上次退房未获确认，请重新选择。" : "\n是否返回原房间继续游戏？") +
        "\n选择「否」将请求退出原房间。";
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
            if (auto* session = context->getRemoteSession()) {
                session->acceptReconnect();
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
            if (auto* session = context->getRemoteSession()) {
                session->declineReconnect();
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
    if (auto* remote = context->getRemoteSession()) {
        const auto status = remote->getRoomStatus();
        if (status == RoomStatus::PLAYING || status == RoomStatus::PAUSED) {
            ui_helper::stopMenuMusic();
        }
    }
    BaseScene::onExit();
}

void RoomDiscoveryScene::updateRoomMessage(RemoteGameSession& remote, RoomNotice notice) {
    std::string message;
    switch (notice) {
    case RoomNotice::WAITING:
        message = "已进入房间 " + remote.getRoomID() + "，等待队友加入...";
        break;
    case RoomNotice::LEFT:
        message = "已离开房间";
        break;
    case RoomNotice::CLOSED:
        message = "当前房间已关闭";
        ui_helper::showToast(this, message);
        break;
    case RoomNotice::REJECTED:
        message = "操作被服务器拒绝（房间可能已关闭、已满，或当前账号已在房间中）";
        break;
    case RoomNotice::SEND_FAILED:
        message = "发送房间请求失败，请重试";
        break;
    case RoomNotice::REQUEST_TIMEOUT:
        message = "房间请求超时，未能确认结果，请刷新后重试";
        break;
    case RoomNotice::AUTH_TIMEOUT:
        message = "身份验证超时，请重新连接";
        break;
    case RoomNotice::DISCONNECTED:
        message = "与联机服务器的连接已断开";
        break;
    case RoomNotice::LEAVE_UNCONFIRMED:
        message = "未能确认退出房间，请重试";
        break;
    case RoomNotice::NONE:
        if (remote.isCheckingReconnect() && remote.getRoomOperation() != RoomOperation::NONE) {
            message = "正在检查是否有可恢复的房间...";
            break;
        }
        switch (remote.getRoomOperation()) {
        case RoomOperation::CREATING:
            message = remote.isAuthenticated() ? "正在创建房间..." : "正在验证身份并创建房间...";
            break;
        case RoomOperation::JOINING:
            message = remote.isAuthenticated() ? "正在加入房间..." : "正在验证身份并加入房间...";
            break;
        case RoomOperation::AWAITING_RECONNECT:
            message = "检测到未完成的联机房间 " + remote.getRoomID();
            break;
        case RoomOperation::DECLINING_RECONNECT:
            message = "正在退出原房间...";
            break;
        case RoomOperation::LEAVING:
        case RoomOperation::EXITING:
            message = "正在退出房间...";
            break;
        default:
            return;
        }
    }
    statusLabel->setString(message);
}

void RoomDiscoveryScene::refresh() {
    auto* remote = context->getRemoteSession();
    const auto notice = remote ? remote->takeRoomNotice() : RoomNotice::NONE;
    if (!roomsLoaded) {
        refreshRooms();
    }
    else if (notice == RoomNotice::LEFT || notice == RoomNotice::CLOSED || notice == RoomNotice::REJECTED) {
        refreshRooms(true);
    }
    if (remote) {
        updateRoomMessage(*remote, notice);
    }
    else if (context->isLoggedIn()) {
        statusLabel->setString("连接联机服务器失败，请稍后重试");
    }

    if (accountStatusLabel != nullptr) {
        if (context->isLoggedIn()) {
            accountStatusLabel->setString("账号状态：已登录（可联机）");
            accountStatusLabel->setColor(cocos2d::Color3B(155, 225, 175));
        }
        else {
            accountStatusLabel->setString("账号状态：游客模式（仅可浏览，创建/加入需登录）");
            accountStatusLabel->setColor(cocos2d::Color3B(240, 195, 120));
        }
    }

    rebuildRoomList();
    rebuildRightPanel();
    updateReconnectPromptOverlay(notice);
}

} // namespace game::client
