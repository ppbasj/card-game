#ifndef __GAME_SCENE_H__
#define __GAME_SCENE_H__

#include <unordered_map>
#include <vector>

#include "CardSprite.h"
#include "GameManager.h"
#include "cocos2d.h"
#include "ui/CocosGUI.h"

class GameScene : public cocos2d::Scene
{
public:
    static cocos2d::Scene* createScene();

    virtual bool init() override;
    virtual ~GameScene();

    CREATE_FUNC(GameScene);

private:
    void initDemoData();
    void buildCardViews();
    void buildUndoButton();

    CardSprite* createCardSprite(CardModel* model);
    void bindCardTouch(CardSprite* cardSprite);
    bool onCardTouchBegan(cocos2d::Touch* touch, cocos2d::Event* event);

    void handleCardClicked(CardSprite* cardSprite);
    void handleReserveCardClick(CardSprite* cardSprite);
    void handleDeskCardClick(CardSprite* cardSprite);

    void onUndoClicked(cocos2d::Ref* sender);

    void syncSpriteCollections();
    void relayoutAllCards(bool animated);
    cocos2d::Vec2 getPositionByLocation(const GameManager::CardLocation& location) const;

    bool isDeskCardExposed(const CardModel* card) const;
    int getDeskStackIndex(const CardModel* card) const;
    int getDeskDepthInStack(const CardModel* card) const;
    void onDeskCardMoved(CardModel* card);
    void onDeskCardUndoRestored(CardModel* card);
    CardSprite* findSpriteByModel(const CardModel* card) const;
    void refreshSpriteView(CardModel* card);

private:
    GameManager* m_gameManager;

    cocos2d::Vector<CardSprite*> m_allCardSprites;
    cocos2d::Vector<CardSprite*> m_deskCardSprites;
    cocos2d::Vector<CardSprite*> m_handCardSprites;
    cocos2d::Vector<CardSprite*> m_reserveCardSprites;

    cocos2d::ui::Button* m_undoButton;
    std::vector<CardModel*> m_ownedCards;
    std::vector<std::vector<CardModel*> > m_deskStacks;
    std::unordered_map<const CardModel*, int> m_deskStackMap;
};

#endif // __GAME_SCENE_H__
