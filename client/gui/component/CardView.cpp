// CardView.cpp

// initWithCard()函数由ChatGPT生成，实现卡牌素材拼接、文字自适应缩放、费用数字描边及点击事件绑定，经人工审核无误后使用。
// 链接：https://chatgpt.com/s/t_6b27923067308191b95b885023077b2d

#include <new>
#include <utility>

#include "gui/component/CardView.h"
#include "gui/SceneFont.h"

namespace game::client {

CardView* CardView::create(
    const CardState& card,
    CardTheme theme
) {
    auto* view = new (std::nothrow) CardView();

    if (view && view->initWithCard(card, theme)) {
        view->autorelease();
        return view;
    }

    delete view;
    return nullptr;
}

CardTheme CardView::themeForPlayer(int playerID) {
    switch (playerID) {
    case 1:
        return CardTheme::Ironclad;
    case 2:
        return CardTheme::Silent;
    case 3:
        return CardTheme::Mage;
    case 4:
        return CardTheme::Watcher;
    default:
        return CardTheme::Ironclad;
    }
}

cocos2d::Sprite* CardView::addImage(
    const std::string& path,
    const cocos2d::Vec2& position,
    const cocos2d::Size& size,
    int zOrder,
    bool pixelArt
) {
    auto* sprite = cocos2d::Sprite::create(path);

    if (!sprite) {
        return nullptr;
    }

    auto originalSize = sprite->getContentSize();

    sprite->setScaleX(size.width / originalSize.width);
    sprite->setScaleY(size.height / originalSize.height);
    sprite->setPosition(position);

    if (pixelArt) {
        sprite->getTexture()->setAliasTexParameters();
    }

    addChild(sprite, zOrder);

    return sprite;
}

bool CardView::initWithCard(
    const CardState& card,
    CardTheme theme
) {
    if (!cocos2d::Node::init()) {
        return false;
    }

    setContentSize(
        cocos2d::Size(CARD_WIDTH, CARD_HEIGHT)
    );
    setAnchorPoint(cocos2d::Vec2(0.5f, 0.5f));
    std::string suffix;
    switch (theme) {
    case CardTheme::Ironclad:
        suffix = "warrior";
        break;
    case CardTheme::Silent:
        suffix = "hunter";
        break;
    case CardTheme::Mage:
        suffix = "wizard";
        break;
    case CardTheme::Watcher:
        suffix = "watcher";
        break;
    }

    auto* background = addImage(
        "assets/card/background_" + suffix + ".png",
        cocos2d::Vec2(100, 128),
        cocos2d::Size(CARD_WIDTH, CARD_HEIGHT),
        0,
        true
    );
    if (!background) {
        return false;
    }

    artwork = addImage(
        "assets/" + card.asset,
        cocos2d::Vec2(100, 167),
        cocos2d::Size(116, 116),
        1,
        false
    );
    if (!artwork) {
        return false;
    }

    auto* frame = addImage(
        "assets/card/frame.png",
        cocos2d::Vec2(100, 128),
        cocos2d::Size(CARD_WIDTH, CARD_HEIGHT),
        2,
        true
    );
    if (!frame) {
        return false;
    }

    auto* nameBackground = addImage(
        "assets/card/type_and_name.png",
        cocos2d::Vec2(CARD_WIDTH / 2.0f, 238),
        cocos2d::Size(154, 30),
        3,
        true
    );
    if (!nameBackground) {
        return false;
    }

    auto* typeBackground = addImage(
        "assets/card/type_and_name.png",
        cocos2d::Vec2(100, 94),
        cocos2d::Size(116, 24),
        3,
        true
    );
    if (!typeBackground) {
        return false;
    }

    auto* costGem = cocos2d::Sprite::create(
        "assets/card/cost_" + suffix + ".png"
    );
    if (!costGem) {
        return false;
    }
    costGem->setScale(
        56.0f / costGem->getContentSize().height
    );
    costGem->setPosition(20, 244);
    costGem->getTexture()->setAliasTexParameters();
    addChild(costGem, 3);

    nameLabel = cocos2d::Label::createWithSystemFont(
        card.name, GUI_FONT, 22
    );
    if (!nameLabel) {
        return false;
    }
    nameLabel->setPosition(CARD_WIDTH / 2.0f, 238);
    nameLabel->setAnchorPoint(cocos2d::Vec2(0.5f, 0.5f));
    nameLabel->setHorizontalAlignment(cocos2d::TextHAlignment::CENTER);
    nameLabel->setTextColor(cocos2d::Color4B::BLACK);
    if (nameLabel->getContentSize().width > 140.0f) {
        nameLabel->setScale(
            140.0f / nameLabel->getContentSize().width
        );
    }
    addChild(nameLabel, 4);

    for (int x = -2; x <= 2; x++) {
        for (int y = -2; y <= 2; y++) {
            if (x * x + y * y > 4 || (x == 0 && y == 0)) {
                continue;
            }

            auto* outline = cocos2d::Label::createWithSystemFont(
                card.cost, GUI_FONT, 34
            );

            if (!outline) {
                return false;
            }

            outline->enableBold();
            outline->setTextColor(cocos2d::Color4B::BLACK);
            outline->setPosition(20 + x, 244 + y);

            addChild(outline, 4);
        }
    }

    costLabel = cocos2d::Label::createWithSystemFont(
        card.cost, GUI_FONT, 34
    );
    if (!costLabel) {
        return false;
    }
    costLabel->setPosition(20, 244);
    costLabel->setTextColor(cocos2d::Color4B::WHITE);
    costLabel->enableBold();
    addChild(costLabel, 5);

    std::string typeName;
    switch (card.type) {
    case core::CardType::ATTACK:
        typeName = "攻击牌";
        break;
    case core::CardType::SKILL:
        typeName = "技能牌";
        break;
    }

    typeLabel = cocos2d::Label::createWithSystemFont(
        typeName, GUI_FONT, 16
    );
    if (!typeLabel) {
        return false;
    }
    typeLabel->setPosition(CARD_WIDTH / 2.0f, 94);
    typeLabel->setAnchorPoint(cocos2d::Vec2(0.5f, 0.5f));
    typeLabel->setHorizontalAlignment(cocos2d::TextHAlignment::CENTER);
    typeLabel->setTextColor(cocos2d::Color4B::BLACK);
    addChild(typeLabel, 4);

    descriptionLabel =
        cocos2d::Label::createWithSystemFont(
            card.description,
            GUI_FONT,
            18,
            cocos2d::Size(174, 0),
            cocos2d::TextHAlignment::CENTER
        );
    if (!descriptionLabel) {
        return false;
    }
    descriptionLabel->setPosition(CARD_WIDTH / 2.0f, 44);
    descriptionLabel->setAnchorPoint(cocos2d::Vec2(0.5f, 0.5f));
    descriptionLabel->setHorizontalAlignment(cocos2d::TextHAlignment::CENTER);
    descriptionLabel->setVerticalAlignment(cocos2d::TextVAlignment::CENTER);
    descriptionLabel->setTextColor(
        cocos2d::Color4B::BLACK
    );

    if (descriptionLabel->getContentSize().height > 68.0f) {
        descriptionLabel->setScale(
            68.0f / descriptionLabel->getContentSize().height
        );
    }
    addChild(descriptionLabel, 4);

    clickButton = cocos2d::ui::Button::create();
    if (!clickButton) {
        return false;
    }
    clickButton->ignoreContentAdaptWithSize(false);
    clickButton->setContentSize(
        cocos2d::Size(CARD_WIDTH, CARD_HEIGHT)
    );
    clickButton->setPosition(
        cocos2d::Vec2(100, 128)
    );
    clickButton->setTouchEnabled(false);
    clickButton->addClickEventListener(
        [this](cocos2d::Ref*) {
            auto callback = onClick;

            if (callback) {
                callback();
            }
        }
    );
    addChild(clickButton, 5);
    return true;
}

void CardView::setOnClick(
    std::function<void()> callback
) {
    onClick = std::move(callback);

    clickButton->setTouchEnabled(
        static_cast<bool>(onClick)
    );
}

} // namespace game::client
