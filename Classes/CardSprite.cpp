#include "CardSprite.h"

#include <new>
#include <sstream>

USING_NS_CC;

CardSprite::CardSprite()
: m_model(nullptr)
, m_bigNumberSprite(nullptr)
, m_smallNumberSprite(nullptr)
, m_cornerSuitSprite(nullptr)
{
}

CardSprite::~CardSprite()
{
}

CardSprite* CardSprite::create(CardModel* model, const std::string& texturePath)
{
    CardSprite* cardSprite = new (std::nothrow) CardSprite();
    if (cardSprite == nullptr)
    {
        return nullptr;
    }

    if (!cardSprite->initWithFile(texturePath))
    {
        delete cardSprite;
        return nullptr;
    }

    cardSprite->setModel(model);
    cardSprite->refreshView();
    cardSprite->autorelease();
    return cardSprite;
}

CardModel* CardSprite::getModel() const
{
    return m_model;
}

void CardSprite::setModel(CardModel* model)
{
    m_model = model;
    refreshView();
}

void CardSprite::refreshView()
{
    if (m_bigNumberSprite != nullptr)
    {
        m_bigNumberSprite->removeFromParent();
        m_bigNumberSprite = nullptr;
    }

    if (m_smallNumberSprite != nullptr)
    {
        m_smallNumberSprite->removeFromParent();
        m_smallNumberSprite = nullptr;
    }

    if (m_cornerSuitSprite != nullptr)
    {
        m_cornerSuitSprite->removeFromParent();
        m_cornerSuitSprite = nullptr;
    }

    if (m_model == nullptr)
    {
        return;
    }

    if (!m_model->isFaceUp)
    {
        setOpacity(180);
        return;
    }

    setOpacity(255);

    const bool redSuit = isRedSuit(m_model->suit);
    const std::string valueToken = getValueToken(m_model->value);
    const std::string colorToken = redSuit ? "red" : "black";

    const std::string bigNumberPath = "res/res/number/big_" + colorToken + "_" + valueToken + ".png";
    const std::string smallNumberPath = "res/res/number/small_" + colorToken + "_" + valueToken + ".png";

    m_bigNumberSprite = Sprite::create(bigNumberPath);
    if (m_bigNumberSprite != nullptr)
    {
        m_bigNumberSprite->setPosition(Vec2(getContentSize().width * 0.5f, getContentSize().height * 0.52f));
        m_bigNumberSprite->setScale(1.18f);
        addChild(m_bigNumberSprite, 2);
    }

    m_smallNumberSprite = Sprite::create(smallNumberPath);
    if (m_smallNumberSprite != nullptr)
    {
        m_smallNumberSprite->setAnchorPoint(Vec2(0.0f, 1.0f));
        m_smallNumberSprite->setPosition(Vec2(16.0f, getContentSize().height - 14.0f));
        addChild(m_smallNumberSprite, 3);
    }

    m_cornerSuitSprite = Sprite::create(getSuitTexture(m_model->suit));
    if (m_cornerSuitSprite != nullptr)
    {
        m_cornerSuitSprite->setAnchorPoint(Vec2(0.0f, 1.0f));
        m_cornerSuitSprite->setScale(0.55f);
        m_cornerSuitSprite->setPosition(Vec2(18.0f, getContentSize().height - 62.0f));
        addChild(m_cornerSuitSprite, 3);
    }
}

void CardSprite::flyTo(const Vec2& targetPos, std::function<void()> callback)
{
    const float duration = 0.2f;

    if (callback)
    {
        runAction(Sequence::create(
            MoveTo::create(duration, targetPos),
            CallFunc::create(callback),
            nullptr));
    }
    else
    {
        runAction(MoveTo::create(duration, targetPos));
    }
}

std::string CardSprite::getValueToken(int value) const
{
    switch (value)
    {
    case 1:
        return "A";
    case 11:
        return "J";
    case 12:
        return "Q";
    case 13:
        return "K";
    default:
    {
        std::ostringstream ss;
        ss << value;
        return ss.str();
    }
    }
}

bool CardSprite::isRedSuit(int suit) const
{
    return suit == 1 || suit == 2;
}

std::string CardSprite::getSuitTexture(int suit) const
{
    switch (suit)
    {
    case 0:
        return "res/res/suits/club.png";
    case 1:
        return "res/res/suits/diamond.png";
    case 2:
        return "res/res/suits/heart.png";
    case 3:
        return "res/res/suits/spade.png";
    default:
        return "res/res/suits/spade.png";
    }
}
