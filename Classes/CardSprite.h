#ifndef __CARD_SPRITE_H__
#define __CARD_SPRITE_H__

#include <functional>

#include "CardModel.h"
#include "cocos2d.h"

class CardSprite : public cocos2d::Sprite
{
public:
    static CardSprite* create(CardModel* model, const std::string& texturePath = "res/res/card_general.png");

    CardModel* getModel() const;
    void setModel(CardModel* model);
    void refreshView();

    void flyTo(const cocos2d::Vec2& targetPos, std::function<void()> callback);

private:
    CardSprite();
    virtual ~CardSprite();

private:
    std::string getValueToken(int value) const;
    bool isRedSuit(int suit) const;
    std::string getSuitTexture(int suit) const;

private:
    CardModel* m_model;
    cocos2d::Sprite* m_bigNumberSprite;
    cocos2d::Sprite* m_smallNumberSprite;
    cocos2d::Sprite* m_cornerSuitSprite;
};

#endif // __CARD_SPRITE_H__
