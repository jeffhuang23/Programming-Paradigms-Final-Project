// AdventureUIHelper.h

// ensureAssetSearchPaths()、resolveAssetPath()、sharedMenuMusicId()、ensureMenuMusic() 及 createDeckOverlay() 由 Antigravity (Gemini) 辅助生成，经人工审核无误后使用（详见 docs/ai-records/009-dev-chat-transcript.md）

#ifndef ADVENTURE_UI_HELPER_H
#define ADVENTURE_UI_HELPER_H

#include <algorithm>
#include <cstdint>
#include <filesystem>
#include <functional>
#include <string>
#include <utility>
#include <vector>

#include <cocos2d.h>
#include <ui/CocosGUI.h>

#include "gui/SceneAudio.h"
#include "viewmodel/state/CardState.h"
#include "viewmodel/state/PlayerState.h"
#include "viewmodel/state/RelicState.h"

namespace game::client::ui_helper {

inline std::string defaultFont() {
#ifdef _WIN32
    return "Microsoft YaHei";
#else
    return "PingFang SC";
#endif
}

inline void ensureAssetSearchPaths() {
    static bool initialized = false;
    if (initialized) {
        return;
    }
    initialized = true;

    auto* fu = cocos2d::FileUtils::getInstance();
    std::error_code ec;

    auto addIfExists = [fu, &ec](const std::filesystem::path& p) {
        const auto norm = p.lexically_normal();
        if (std::filesystem::exists(norm, ec) && std::filesystem::is_directory(norm, ec)) {
            fu->addSearchPath(norm.string(), false);
        }
    };

    const auto cwd = std::filesystem::current_path(ec);
    if (!ec) {
        addIfExists(cwd);
        addIfExists(cwd / "assets");
    }

    const std::string resRoot = fu->getDefaultResourceRootPath();
    if (!resRoot.empty()) {
        const std::filesystem::path rootPath(resRoot);
        addIfExists(rootPath / ".." / ".." / "..");
        addIfExists(rootPath / ".." / ".." / ".." / "assets");
    }
}

inline constexpr const char* BGM_MAIN_MENU = "assets/music/BGM/main_menu/defeat.ogg";
inline constexpr const char* BGM_MAP = "assets/music/BGM/map/Exploration.mp3";
inline constexpr const char* BGM_EVENT = "assets/music/BGM/event/cave_in_game.ogg";
inline constexpr const char* BGM_CAMPFIRE = "assets/music/BGM/campfire/a_small_fire_will_do.ogg";

inline std::string resolveAssetPath(const std::string& asset) {
    if (asset.empty()) {
        return "";
    }
    ensureAssetSearchPaths();

    std::string clean = asset;
    if (clean.rfind("assets/", 0) == 0) {
        clean = clean.substr(7);
    }
    else if (clean.rfind("assets\\", 0) == 0) {
        clean = clean.substr(7);
    }

    auto* fu = cocos2d::FileUtils::getInstance();
    if (fu->isFileExist(clean)) {
        return clean;
    }
    const std::string prefixed = "assets/" + clean;
    if (fu->isFileExist(prefixed)) {
        return prefixed;
    }
    return "";
}

inline int& sharedMenuMusicId() {
    static int id = game::client::audio::Engine::INVALID_AUDIO_ID;
    return id;
}

inline void stopMenuMusic() {
    game::client::audio::stopMusic(sharedMenuMusicId());
}

inline void playSceneMusic(int& musicId, const std::string& assetPath, bool loop = true) {
    if (assetPath != BGM_MAIN_MENU) {
        stopMenuMusic();
    }
    const std::string resolved = resolveAssetPath(assetPath);
    if (!resolved.empty()) {
        game::client::audio::playMusic(musicId, resolved.c_str(), loop);
    }
}

inline void ensureMenuMusic() {
    int& id = sharedMenuMusicId();
    if (id == game::client::audio::Engine::INVALID_AUDIO_ID ||
        game::client::audio::Engine::getState(id) != game::client::audio::Engine::AudioState::PLAYING) {
        playSceneMusic(id, BGM_MAIN_MENU, true);
    }
}

inline void playClickSound() {
    const std::string resolved = resolveAssetPath(game::client::audio::SELECT_CARD);
    if (!resolved.empty()) {
        game::client::audio::playEffect(resolved.c_str());
    }
}

inline void addBackground(
    cocos2d::Node* parent,
    const std::string& assetPath,
    const cocos2d::Color4B& fallbackColor,
    uint8_t dimAlpha = 140
) {
    const auto visibleSize = cocos2d::Director::getInstance()->getVisibleSize();
    const auto origin = cocos2d::Director::getInstance()->getVisibleOrigin();

    auto* fallback = cocos2d::LayerColor::create(fallbackColor, visibleSize.width, visibleSize.height);
    fallback->setPosition(origin);
    parent->addChild(fallback, 0);

    const std::string resolved = resolveAssetPath(assetPath);
    if (!resolved.empty()) {
        if (auto* sprite = cocos2d::Sprite::create(resolved)) {
            const auto sz = sprite->getContentSize();
            if (sz.width > 0.0f && sz.height > 0.0f) {
                const float scale = std::max(visibleSize.width / sz.width, visibleSize.height / sz.height);
                sprite->setScale(scale);
            }
            sprite->setPosition(origin.x + visibleSize.width * 0.5f, origin.y + visibleSize.height * 0.5f);
            parent->addChild(sprite, 0);
        }
    }

    if (dimAlpha > 0) {
        auto* dim = cocos2d::LayerColor::create(cocos2d::Color4B(10, 12, 20, dimAlpha), visibleSize.width, visibleSize.height);
        dim->setPosition(origin);
        parent->addChild(dim, 0);
    }
}

inline cocos2d::DrawNode* createBorderedPanel(
    const cocos2d::Size& size,
    const cocos2d::Color4F& fill,
    const cocos2d::Color4F& border,
    float borderWidth = 2.0f
) {
    auto* dn = cocos2d::DrawNode::create();
    dn->setContentSize(size);
    dn->drawSolidRect(cocos2d::Vec2::ZERO, cocos2d::Vec2(size.width, size.height), fill);
    dn->setLineWidth(borderWidth);
    dn->drawRect(cocos2d::Vec2::ZERO, cocos2d::Vec2(size.width, size.height), border);
    return dn;
}

inline cocos2d::ui::Layout* createButton(
    const std::string& title,
    const cocos2d::Size& size,
    const cocos2d::Color4F& fill,
    const cocos2d::Color4F& border,
    float fontSize,
    std::function<void()> onClick
) {
    auto* btn = cocos2d::ui::Layout::create();
    btn->setContentSize(size);
    btn->setAnchorPoint(cocos2d::Vec2(0.5f, 0.5f));
    btn->setTouchEnabled(true);

    auto* bg = createBorderedPanel(size, fill, border, 2.0f);
    bg->setPosition(cocos2d::Vec2::ZERO);
    btn->addChild(bg, 0);

    auto* label = cocos2d::Label::createWithSystemFont(title, defaultFont(), fontSize);
    label->setColor(cocos2d::Color3B(245, 240, 225));
    label->setPosition(size.width * 0.5f, size.height * 0.5f);
    label->setDimensions(size.width - 16.0f, size.height - 8.0f);
    label->setHorizontalAlignment(cocos2d::TextHAlignment::CENTER);
    label->setVerticalAlignment(cocos2d::TextVAlignment::CENTER);
    btn->addChild(label, 1);

    btn->addTouchEventListener([onClick](cocos2d::Ref* sender, cocos2d::ui::Widget::TouchEventType type) {
        auto* widget = static_cast<cocos2d::ui::Widget*>(sender);
        if (type == cocos2d::ui::Widget::TouchEventType::BEGAN) {
            widget->setScale(0.96f);
        }
        else if (type == cocos2d::ui::Widget::TouchEventType::CANCELED) {
            widget->setScale(1.0f);
        }
        else if (type == cocos2d::ui::Widget::TouchEventType::ENDED) {
            widget->setScale(1.0f);
            playClickSound();
            if (onClick) {
                onClick();
            }
        }
    });

    return btn;
}

inline void showToast(cocos2d::Node* parent, const std::string& message) {
    if (!parent) {
        return;
    }
    if (auto* old = parent->getChildByName("toast_banner")) {
        old->removeFromParent();
    }
    const auto visibleSize = cocos2d::Director::getInstance()->getVisibleSize();
    auto* banner = cocos2d::Node::create();
    banner->setName("toast_banner");
    banner->setPosition(visibleSize.width * 0.5f, 110.0f);

    auto* lbl = cocos2d::Label::createWithSystemFont(message, defaultFont(), 20.0f);
    lbl->setColor(cocos2d::Color3B(255, 240, 190));
    lbl->setMaxLineWidth(visibleSize.width - 140.0f);
    lbl->setHorizontalAlignment(cocos2d::TextHAlignment::CENTER);
    lbl->setPosition(0.0f, 0.0f);

    const auto lblSize = lbl->getContentSize();
    const cocos2d::Size boxSize(
        std::clamp(lblSize.width + 48.0f, 360.0f, visibleSize.width - 80.0f),
        std::max(48.0f, lblSize.height + 24.0f)
    );
    auto* panel = createBorderedPanel(
        boxSize,
        cocos2d::Color4F(0.10f, 0.12f, 0.18f, 0.94f),
        cocos2d::Color4F(0.85f, 0.72f, 0.35f, 0.95f),
        2.0f
    );
    panel->setPosition(-boxSize.width * 0.5f, -boxSize.height * 0.5f);
    banner->addChild(panel, 0);
    banner->addChild(lbl, 1);

    parent->addChild(banner, 200);
    banner->runAction(cocos2d::Sequence::create(cocos2d::DelayTime::create(2.0f), cocos2d::RemoveSelf::create(), nullptr));
}

inline cocos2d::Node* createDeckOverlay(
    cocos2d::Node* parent,
    const std::string& title,
    const std::vector<std::pair<int, CardState>>& cards,
    bool selectable,
    std::function<void(int)> onSelect,
    std::function<void()> onClose
) {
    const auto visibleSize = cocos2d::Director::getInstance()->getVisibleSize();
    auto* overlay = cocos2d::ui::Layout::create();
    overlay->setContentSize(visibleSize);
    overlay->setTouchEnabled(true);
    overlay->setBackGroundColorType(cocos2d::ui::Layout::BackGroundColorType::SOLID);
    overlay->setBackGroundColor(cocos2d::Color3B(8, 10, 16));
    overlay->setBackGroundColorOpacity(215);

    const cocos2d::Size modalSize(1060.0f, 600.0f);
    auto* modalBg = createBorderedPanel(
        modalSize,
        cocos2d::Color4F(0.12f, 0.14f, 0.20f, 0.96f),
        cocos2d::Color4F(0.76f, 0.62f, 0.32f, 0.95f),
        2.5f
    );
    modalBg->setPosition((visibleSize.width - modalSize.width) * 0.5f, (visibleSize.height - modalSize.height) * 0.5f);
    overlay->addChild(modalBg);

    auto* titleLbl = cocos2d::Label::createWithSystemFont(title, defaultFont(), 26.0f);
    titleLbl->setColor(cocos2d::Color3B(245, 222, 165));
    titleLbl->setPosition(visibleSize.width * 0.5f, (visibleSize.height + modalSize.height) * 0.5f - 34.0f);
    overlay->addChild(titleLbl);

    auto* closeBtn = createButton(
        "关闭",
        cocos2d::Size(100.0f, 38.0f),
        cocos2d::Color4F(0.45f, 0.18f, 0.18f, 0.95f),
        cocos2d::Color4F(0.88f, 0.45f, 0.40f, 0.95f),
        18.0f,
        [overlay, onClose]() {
            overlay->removeFromParent();
            if (onClose) {
                onClose();
            }
        }
    );
    closeBtn->setPosition(cocos2d::Vec2((visibleSize.width + modalSize.width) * 0.5f - 70.0f, (visibleSize.height + modalSize.height) * 0.5f - 34.0f));
    overlay->addChild(closeBtn);

    const cocos2d::Size scrollSize(1000.0f, 490.0f);
    auto* scroll = cocos2d::ui::ScrollView::create();
    scroll->setContentSize(scrollSize);
    scroll->setDirection(cocos2d::ui::ScrollView::Direction::VERTICAL);
    scroll->setBounceEnabled(true);
    scroll->setPosition(cocos2d::Vec2((visibleSize.width - scrollSize.width) * 0.5f, (visibleSize.height - modalSize.height) * 0.5f + 24.0f));
    overlay->addChild(scroll);

    if (cards.empty()) {
        auto* emptyLbl = cocos2d::Label::createWithSystemFont("暂无可用卡牌", defaultFont(), 22.0f);
        emptyLbl->setColor(cocos2d::Color3B(180, 185, 195));
        emptyLbl->setPosition(scrollSize.width * 0.5f, scrollSize.height * 0.5f);
        scroll->addChild(emptyLbl);
        scroll->setInnerContainerSize(scrollSize);
    }
    else {
        const int cols = 4;
        const float cardW = 225.0f;
        const float cardH = 210.0f;
        const float gapX = 20.0f;
        const float gapY = 18.0f;
        const int rows = static_cast<int>((cards.size() + cols - 1) / cols);
        const float totalH = std::max(scrollSize.height, rows * (cardH + gapY) + gapY);
        scroll->setInnerContainerSize(cocos2d::Size(scrollSize.width, totalH));

        for (std::size_t idx = 0; idx < cards.size(); ++idx) {
            const int originalIdx = cards[idx].first;
            const CardState& card = cards[idx].second;
            const int row = static_cast<int>(idx) / cols;
            const int col = static_cast<int>(idx) % cols;

            const float cx = gapX + col * (cardW + gapX) + cardW * 0.5f;
            const float cy = totalH - gapY - row * (cardH + gapY) - cardH * 0.5f;

            auto* item = cocos2d::ui::Layout::create();
            item->setContentSize(cocos2d::Size(cardW, cardH));
            item->setAnchorPoint(cocos2d::Vec2(0.5f, 0.5f));
            item->setPosition(cocos2d::Vec2(cx, cy));
            item->setTouchEnabled(selectable);

            const cocos2d::Color4F borderColor = selectable
                                                     ? cocos2d::Color4F(0.92f, 0.78f, 0.35f, 0.95f)
                                                     : cocos2d::Color4F(0.45f, 0.50f, 0.60f, 0.90f);
            auto* cardBg = createBorderedPanel(
                cocos2d::Size(cardW, cardH),
                cocos2d::Color4F(0.17f, 0.20f, 0.28f, 0.95f),
                borderColor,
                2.0f
            );
            item->addChild(cardBg);

            const std::string artPath = resolveAssetPath(card.asset);
            if (!artPath.empty()) {
                if (auto* art = cocos2d::Sprite::create(artPath)) {
                    const auto asz = art->getContentSize();
                    if (asz.width > 0.0f && asz.height > 0.0f) {
                        const float s = std::min(140.0f / asz.width, 74.0f / asz.height);
                        art->setScale(s);
                    }
                    art->setPosition(cardW * 0.5f, cardH - 82.0f);
                    item->addChild(art);
                }
            }

            auto* costBg = createBorderedPanel(
                cocos2d::Size(32.0f, 32.0f),
                cocos2d::Color4F(0.20f, 0.42f, 0.72f, 0.95f),
                cocos2d::Color4F(0.85f, 0.88f, 0.95f, 0.95f),
                1.5f
            );
            costBg->setPosition(8.0f, cardH - 40.0f);
            item->addChild(costBg);

            auto* costLbl = cocos2d::Label::createWithSystemFont(card.cost, defaultFont(), 17.0f);
            costLbl->setColor(cocos2d::Color3B::WHITE);
            costLbl->setPosition(24.0f, cardH - 24.0f);
            item->addChild(costLbl);

            auto* nameLbl = cocos2d::Label::createWithSystemFont(card.name, defaultFont(), 17.0f);
            nameLbl->setColor(cocos2d::Color3B(250, 232, 180));
            nameLbl->setPosition(cardW * 0.5f + 10.0f, cardH - 22.0f);
            nameLbl->setDimensions(cardW - 56.0f, 26.0f);
            nameLbl->setHorizontalAlignment(cocos2d::TextHAlignment::CENTER);
            item->addChild(nameLbl);

            const std::string descText = card.exhaust ? (card.description + " [消耗]") : card.description;
            auto* descLbl = cocos2d::Label::createWithSystemFont(descText, defaultFont(), 13.0f);
            descLbl->setColor(cocos2d::Color3B(220, 224, 235));
            descLbl->setPosition(cardW * 0.5f, 36.0f);
            descLbl->setDimensions(cardW - 20.0f, 66.0f);
            descLbl->setHorizontalAlignment(cocos2d::TextHAlignment::CENTER);
            descLbl->setVerticalAlignment(cocos2d::TextVAlignment::CENTER);
            item->addChild(descLbl);

            if (selectable) {
                item->addTouchEventListener([overlay, onSelect, originalIdx](cocos2d::Ref* sender, cocos2d::ui::Widget::TouchEventType type) {
                    auto* w = static_cast<cocos2d::ui::Widget*>(sender);
                    if (type == cocos2d::ui::Widget::TouchEventType::BEGAN) {
                        w->setScale(0.96f);
                    }
                    else if (type == cocos2d::ui::Widget::TouchEventType::CANCELED) {
                        w->setScale(1.0f);
                    }
                    else if (type == cocos2d::ui::Widget::TouchEventType::ENDED) {
                        w->setScale(1.0f);
                        overlay->removeFromParent();
                        if (onSelect) {
                            onSelect(originalIdx);
                        }
                    }
                });
            }

            scroll->addChild(item);
        }
    }

    auto* mouseListener = cocos2d::EventListenerMouse::create();
    mouseListener->onMouseScroll = [scroll, scrollSize](cocos2d::Event* event) {
        auto* mouseEvent = static_cast<cocos2d::EventMouse*>(event);
        const float maxScroll = std::max(0.0f, scroll->getInnerContainerSize().height - scrollSize.height);
        if (maxScroll <= 0.0f) {
            return;
        }
        auto pos = scroll->getInnerContainerPosition();
        pos.y = std::clamp(pos.y + mouseEvent->getScrollY() * 55.0f, -maxScroll, 0.0f);
        scroll->setInnerContainerPosition(pos);
    };
    scroll->getEventDispatcher()->addEventListenerWithSceneGraphPriority(mouseListener, scroll);

    if (parent) {
        parent->addChild(overlay, 150);
    }
    return overlay;
}

inline cocos2d::Node* createTopBar(
    cocos2d::Node* parent,
    const PlayerState& player,
    const std::vector<CardState>& deck,
    const std::vector<RelicState>& relics,
    std::function<void()> onShowDeck,
    std::function<void()> onExitToMenu,
    std::function<void(const RelicState&)> onRelicTap
) {
    const auto visibleSize = cocos2d::Director::getInstance()->getVisibleSize();
    auto* bar = cocos2d::Node::create();
    bar->setPosition(0.0f, visibleSize.height - 64.0f);

    auto* bg = createBorderedPanel(
        cocos2d::Size(visibleSize.width, 64.0f),
        cocos2d::Color4F(0.08f, 0.10f, 0.16f, 0.90f),
        cocos2d::Color4F(0.55f, 0.45f, 0.25f, 0.90f),
        1.5f
    );
    bar->addChild(bg, 0);

    const std::string portraitPath = resolveAssetPath(player.asset);
    if (!portraitPath.empty()) {
        if (auto* portrait = cocos2d::Sprite::create(portraitPath)) {
            const auto psz = portrait->getContentSize();
            if (psz.width > 0.0f && psz.height > 0.0f) {
                portrait->setScale(std::min(44.0f / psz.width, 44.0f / psz.height));
            }
            portrait->setPosition(36.0f, 32.0f);
            bar->addChild(portrait, 1);
        }
    }

    const std::string infoStr = player.name + "   HP: " + std::to_string(player.currentHP) + "/" + std::to_string(player.maxHP);
    auto* infoLbl = cocos2d::Label::createWithSystemFont(infoStr, defaultFont(), 20.0f);
    infoLbl->setAnchorPoint(cocos2d::Vec2(0.0f, 0.5f));
    infoLbl->setColor(cocos2d::Color3B(240, 232, 210));
    infoLbl->setPosition(70.0f, 32.0f);
    bar->addChild(infoLbl, 1);

    float relicX = 360.0f;
    for (const auto& relic : relics) {
        auto* rBtn = cocos2d::ui::Layout::create();
        rBtn->setContentSize(cocos2d::Size(44.0f, 44.0f));
        rBtn->setAnchorPoint(cocos2d::Vec2(0.5f, 0.5f));
        rBtn->setPosition(cocos2d::Vec2(relicX, 32.0f));
        rBtn->setTouchEnabled(true);

        auto* rBg = createBorderedPanel(
            cocos2d::Size(44.0f, 44.0f),
            cocos2d::Color4F(0.18f, 0.20f, 0.28f, 0.90f),
            cocos2d::Color4F(0.72f, 0.58f, 0.28f, 0.90f),
            1.5f
        );
        rBtn->addChild(rBg);

        const std::string rPath = resolveAssetPath(relic.asset);
        if (!rPath.empty()) {
            if (auto* rSpr = cocos2d::Sprite::create(rPath)) {
                const auto rsz = rSpr->getContentSize();
                if (rsz.width > 0.0f && rsz.height > 0.0f) {
                    rSpr->setScale(std::min(36.0f / rsz.width, 36.0f / rsz.height));
                }
                rSpr->setPosition(22.0f, 22.0f);
                rBtn->addChild(rSpr);
            }
        }

        rBtn->addTouchEventListener([onRelicTap, relic](cocos2d::Ref*, cocos2d::ui::Widget::TouchEventType type) {
            if (type == cocos2d::ui::Widget::TouchEventType::ENDED && onRelicTap) {
                onRelicTap(relic);
            }
        });

        bar->addChild(rBtn, 1);
        relicX += 52.0f;
    }

    auto* deckBtn = createButton(
        "牌组 (" + std::to_string(deck.size()) + ")",
        cocos2d::Size(130.0f, 40.0f),
        cocos2d::Color4F(0.18f, 0.28f, 0.45f, 0.95f),
        cocos2d::Color4F(0.55f, 0.72f, 0.92f, 0.95f),
        18.0f,
        onShowDeck
    );
    deckBtn->setPosition(cocos2d::Vec2(visibleSize.width - 220.0f, 32.0f));
    bar->addChild(deckBtn, 1);

    auto* menuBtn = createButton(
        "返回菜单",
        cocos2d::Size(120.0f, 40.0f),
        cocos2d::Color4F(0.40f, 0.18f, 0.18f, 0.95f),
        cocos2d::Color4F(0.85f, 0.42f, 0.40f, 0.95f),
        18.0f,
        onExitToMenu
    );
    menuBtn->setPosition(cocos2d::Vec2(visibleSize.width - 80.0f, 32.0f));
    bar->addChild(menuBtn, 1);

    if (parent) {
        parent->addChild(bar, 50);
    }
    return bar;
}

} // namespace game::client::ui_helper

#endif // ADVENTURE_UI_HELPER_H
