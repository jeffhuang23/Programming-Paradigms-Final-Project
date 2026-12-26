// CardView.h

#ifndef CARD_VIEW_H
#define CARD_VIEW_H

#include <functional>

#include <cocos2d.h>
#include <ui/UIButton.h>

#include "viewmodel/state/CardState.h"

namespace game::client {

enum class CardTheme {
    Ironclad,
    Silent,
    Mage,
    Watcher
};

class CardView : public cocos2d::Node {
private:
    cocos2d::Sprite* artwork = nullptr;
    cocos2d::Label* nameLabel = nullptr;
    cocos2d::Label* costLabel = nullptr;
    cocos2d::Label* typeLabel = nullptr;
    cocos2d::Label* descriptionLabel = nullptr;
    cocos2d::ui::Button* clickButton = nullptr;

    std::function<void()> onClick;

    cocos2d::Sprite* addImage(
        const std::string& path,
        const cocos2d::Vec2& position,
        const cocos2d::Size& size,
        int zOrder,
        bool pixelArt
    );

public:
    static constexpr float CARD_WIDTH = 200.0f;
    static constexpr float CARD_HEIGHT = 256.0f;

    static CardView* create(
        const CardState& card,
        CardTheme theme
    );

    bool initWithCard(
        const CardState& card,
        CardTheme theme
    );

    static CardTheme themeForPlayer(int playerID);

    void setOnClick(std::function<void()> callback);
};

} // namespace game::client

#endif // CARD_VIEW_H
