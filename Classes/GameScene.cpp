#include "GameScene.h"

#include "CardLayoutHelper.h"

USING_NS_CC;

Scene* GameScene::createScene()
{
    return GameScene::create();
}

GameScene::~GameScene()
{
    for (size_t i = 0; i < m_ownedCards.size(); ++i)
    {
        delete m_ownedCards[i];
    }
    m_ownedCards.clear();

    if (m_gameManager != nullptr)
    {
        m_gameManager->clear();
    }
}

bool GameScene::init()
{
    if (!Scene::init())
    {
        return false;
    }

    m_gameManager = GameManager::getInstance();
    m_undoButton = nullptr;

    LayerColor* background = LayerColor::create(Color4B(26, 92, 46, 255));
    addChild(background, -10);

    DrawNode* splitLine = DrawNode::create();
    splitLine->drawLine(Vec2(0.0f, 580.0f), Vec2(1080.0f, 580.0f), Color4F(1.0f, 1.0f, 1.0f, 0.35f));
    addChild(splitLine, -5);

    Label* deskTitle = Label::createWithSystemFont("Desk Area", "Arial", 28);
    deskTitle->setPosition(Vec2(120.0f, 1540.0f));
    addChild(deskTitle, 5);

    Label* handTitle = Label::createWithSystemFont("Hand / Reserve", "Arial", 28);
    handTitle->setPosition(Vec2(150.0f, 520.0f));
    addChild(handTitle, 5);

    initDemoData();
    buildCardViews();
    buildUndoButton();
    syncSpriteCollections();
    relayoutAllCards(false);

    return true;
}

void GameScene::initDemoData()
{
    m_gameManager->clear();
    m_deskStacks.clear();
    m_deskStackMap.clear();

    const int deskValues[4][4] = {
        { 4, 5, 6, 0 },
        { 8, 7, 0, 0 },
        { 10, 11, 12, 0 },
        { 9, 0, 0, 0 }
    };
    const int stackSizes[] = { 3, 2, 3, 1 };

    for (int stackIndex = 0; stackIndex < 4; ++stackIndex)
    {
        std::vector<CardModel*> stack;
        for (int depth = 0; depth < stackSizes[stackIndex]; ++depth)
        {
            const bool isTop = (depth == stackSizes[stackIndex] - 1);
            CardModel* card = new CardModel(deskValues[stackIndex][depth], (stackIndex + depth) % 4, isTop);
            m_ownedCards.push_back(card);
            m_gameManager->getDeskCards().push_back(card);
            stack.push_back(card);
            m_deskStackMap[card] = stackIndex;
        }
        m_deskStacks.push_back(stack);
    }

    CardModel* handTopCard = new CardModel(7, 0, true);
    m_ownedCards.push_back(handTopCard);
    m_gameManager->getHandCards().push_back(handTopCard);

    const int reserveValues[] = { 3, 4, 6, 8, 10, 12 };
    for (int i = 0; i < 6; ++i)
    {
        CardModel* card = new CardModel(reserveValues[i], (i + 1) % 4, true);
        m_ownedCards.push_back(card);
        m_gameManager->getReserveCards().push_back(card);
    }
}

void GameScene::buildCardViews()
{
    const std::vector<CardModel*>& deskCards = m_gameManager->getDeskCards();
    for (size_t i = 0; i < deskCards.size(); ++i)
    {
        CardSprite* cardSprite = createCardSprite(deskCards[i]);
        if (cardSprite != nullptr)
        {
            addChild(cardSprite, 10);
            m_allCardSprites.pushBack(cardSprite);
        }
    }

    const std::vector<CardModel*>& handCards = m_gameManager->getHandCards();
    for (size_t i = 0; i < handCards.size(); ++i)
    {
        CardSprite* cardSprite = createCardSprite(handCards[i]);
        if (cardSprite != nullptr)
        {
            addChild(cardSprite, 20);
            m_allCardSprites.pushBack(cardSprite);
        }
    }

    const std::vector<CardModel*>& reserveCards = m_gameManager->getReserveCards();
    for (size_t i = 0; i < reserveCards.size(); ++i)
    {
        CardSprite* cardSprite = createCardSprite(reserveCards[i]);
        if (cardSprite != nullptr)
        {
            addChild(cardSprite, 15);
            m_allCardSprites.pushBack(cardSprite);
        }
    }
}

void GameScene::buildUndoButton()
{
    m_undoButton = ui::Button::create("CloseNormal.png", "CloseSelected.png");
    m_undoButton->setName("btn_undo");
    m_undoButton->setTitleText("Undo");
    m_undoButton->setTitleFontSize(28);
    m_undoButton->setPosition(CardLayoutHelper::getUndoButtonPosition());
    m_undoButton->setScale(1.2f);
    m_undoButton->addClickEventListener(CC_CALLBACK_1(GameScene::onUndoClicked, this));
    addChild(m_undoButton, 100);
}

CardSprite* GameScene::createCardSprite(CardModel* model)
{
    CardSprite* cardSprite = CardSprite::create(model);
    if (cardSprite == nullptr)
    {
        return nullptr;
    }

    cardSprite->setScale(0.48f);
    bindCardTouch(cardSprite);

    return cardSprite;
}

void GameScene::bindCardTouch(CardSprite* cardSprite)
{
    EventListenerTouchOneByOne* listener = EventListenerTouchOneByOne::create();
    listener->setSwallowTouches(true);
    listener->onTouchBegan = CC_CALLBACK_2(GameScene::onCardTouchBegan, this);

    _eventDispatcher->addEventListenerWithSceneGraphPriority(listener, cardSprite);
}

bool GameScene::onCardTouchBegan(Touch* touch, Event* event)
{
    CardSprite* cardSprite = dynamic_cast<CardSprite*>(event->getCurrentTarget());

    if (cardSprite == nullptr || cardSprite->getModel() == nullptr)
    {
        return false;
    }

    const Vec2 locationInNode = cardSprite->convertToNodeSpace(touch->getLocation());
    const Size contentSize = cardSprite->getContentSize();
    const Rect bounds(0.0f, 0.0f, contentSize.width, contentSize.height);
    if (!bounds.containsPoint(locationInNode))
    {
        return false;
    }

    handleCardClicked(cardSprite);
    return true;
}

void GameScene::handleCardClicked(CardSprite* cardSprite)
{
    CardModel* model = cardSprite->getModel();
    if (model == nullptr)
    {
        return;
    }

    const GameManager::CardLocation location = m_gameManager->findCardLocation(model);
    if (location.area == GameManager::CardArea::Reserve)
    {
        handleReserveCardClick(cardSprite);
    }
    else if (location.area == GameManager::CardArea::Desk)
    {
        handleDeskCardClick(cardSprite);
    }
}

void GameScene::handleReserveCardClick(CardSprite* cardSprite)
{
    if (cardSprite == nullptr || cardSprite->getModel() != m_gameManager->getReserveTopCard())
    {
        return;
    }

    GameManager::ActionRecord action;
    if (!m_gameManager->replaceHandTopFromReserve(cardSprite->getModel(), action))
    {
        return;
    }

    syncSpriteCollections();
    relayoutAllCards(true);
}

void GameScene::handleDeskCardClick(CardSprite* cardSprite)
{
    if (cardSprite == nullptr || !isDeskCardExposed(cardSprite->getModel()))
    {
        return;
    }

    CardModel* handTopCard = m_gameManager->getHandTopCard();
    if (!m_gameManager->checkMatch(cardSprite->getModel(), handTopCard))
    {
        return;
    }

    GameManager::ActionRecord action;
    if (!m_gameManager->moveDeskCardToHandTop(cardSprite->getModel(), action))
    {
        return;
    }

    onDeskCardMoved(cardSprite->getModel());

    syncSpriteCollections();
    relayoutAllCards(true);
}

void GameScene::onUndoClicked(Ref* sender)
{
    CC_UNUSED_PARAM(sender);

    GameManager::ActionRecord action;
    if (!m_gameManager->popActionRecord(action))
    {
        return;
    }

    if (action.type == GameManager::ActionType::HandReplace)
    {
        if (action.secondaryCard != nullptr)
        {
            m_gameManager->restoreCardToLocation(action.secondaryCard, action.secondaryOldLocation);
        }

        m_gameManager->restoreCardToLocation(action.primaryCard, action.primaryOldLocation);
    }
    else if (action.type == GameManager::ActionType::DeskClick)
    {
        m_gameManager->restoreCardToLocation(action.primaryCard, action.primaryOldLocation);
        onDeskCardUndoRestored(action.primaryCard);
    }

    syncSpriteCollections();
    relayoutAllCards(true);
}

void GameScene::syncSpriteCollections()
{
    m_deskCardSprites.clear();
    m_handCardSprites.clear();
    m_reserveCardSprites.clear();

    for (int i = 0; i < m_allCardSprites.size(); ++i)
    {
        CardSprite* sprite = m_allCardSprites.at(i);
        if (sprite == nullptr || sprite->getModel() == nullptr)
        {
            continue;
        }

        const GameManager::CardLocation location = m_gameManager->findCardLocation(sprite->getModel());
        if (location.area == GameManager::CardArea::Desk)
        {
            sprite->setVisible(true);
            sprite->setOpacity(255);
            m_deskCardSprites.pushBack(sprite);
            sprite->setLocalZOrder(10 + location.index);
        }
        else if (location.area == GameManager::CardArea::Hand)
        {
            sprite->setVisible(true);
            sprite->setOpacity(255);
            m_handCardSprites.pushBack(sprite);
            sprite->setLocalZOrder(20 + location.index);
        }
        else if (location.area == GameManager::CardArea::Reserve)
        {
            sprite->setVisible(true);
            m_reserveCardSprites.pushBack(sprite);
            sprite->setLocalZOrder(15 + location.index);

            const CardModel* reserveTop = m_gameManager->getReserveTopCard();
            sprite->setOpacity(sprite->getModel() == reserveTop ? 255 : 145);
        }
        else
        {
            sprite->setVisible(false);
        }
    }
}

void GameScene::relayoutAllCards(bool animated)
{
    for (int i = 0; i < m_allCardSprites.size(); ++i)
    {
        CardSprite* sprite = m_allCardSprites.at(i);
        if (sprite == nullptr || sprite->getModel() == nullptr)
        {
            continue;
        }

        const GameManager::CardLocation location = m_gameManager->findCardLocation(sprite->getModel());
        if (location.area == GameManager::CardArea::Unknown)
        {
            continue;
        }

        const Vec2 targetPos = getPositionByLocation(location);

        if (animated)
        {
            sprite->flyTo(targetPos, nullptr);
        }
        else
        {
            sprite->setPosition(targetPos);
        }
    }
}

Vec2 GameScene::getPositionByLocation(const GameManager::CardLocation& location) const
{
    if (location.area == GameManager::CardArea::Desk)
    {
        const CardModel* card = nullptr;
        const std::vector<CardModel*>& deskCards = m_gameManager->getDeskCards();
        if (location.index >= 0 && location.index < static_cast<int>(deskCards.size()))
        {
            card = deskCards[location.index];
        }

        const int stackIndex = getDeskStackIndex(card);
        const int depth = getDeskDepthInStack(card);
        if (stackIndex >= 0 && depth >= 0)
        {
            return CardLayoutHelper::getDeskStackPosition(stackIndex, depth);
        }

        return CardLayoutHelper::getDeskPosition(location.index);
    }

    if (location.area == GameManager::CardArea::Hand)
    {
        return CardLayoutHelper::getHandPosition();
    }

    if (location.area == GameManager::CardArea::Reserve)
    {
        return CardLayoutHelper::getReservePosition(location.index);
    }

    return Vec2::ZERO;
}

bool GameScene::isDeskCardExposed(const CardModel* card) const
{
    if (card == nullptr || !card->isFaceUp)
    {
        return false;
    }

    const int stackIndex = getDeskStackIndex(card);
    if (stackIndex < 0 || stackIndex >= static_cast<int>(m_deskStacks.size()))
    {
        return false;
    }

    const std::vector<CardModel*>& stack = m_deskStacks[stackIndex];
    if (stack.empty())
    {
        return false;
    }

    return stack.back() == card;
}

int GameScene::getDeskStackIndex(const CardModel* card) const
{
    if (card == nullptr)
    {
        return -1;
    }

    std::unordered_map<const CardModel*, int>::const_iterator it = m_deskStackMap.find(card);
    if (it == m_deskStackMap.end())
    {
        return -1;
    }

    return it->second;
}

int GameScene::getDeskDepthInStack(const CardModel* card) const
{
    const int stackIndex = getDeskStackIndex(card);
    if (stackIndex < 0 || stackIndex >= static_cast<int>(m_deskStacks.size()))
    {
        return -1;
    }

    const std::vector<CardModel*>& stack = m_deskStacks[stackIndex];
    for (int i = 0; i < static_cast<int>(stack.size()); ++i)
    {
        if (stack[i] == card)
        {
            return i;
        }
    }

    return -1;
}

void GameScene::onDeskCardMoved(CardModel* card)
{
    const int stackIndex = getDeskStackIndex(card);
    if (stackIndex < 0 || stackIndex >= static_cast<int>(m_deskStacks.size()))
    {
        return;
    }

    std::vector<CardModel*>& stack = m_deskStacks[stackIndex];
    if (stack.empty() || stack.back() != card)
    {
        return;
    }

    stack.pop_back();

    if (!stack.empty())
    {
        CardModel* nextTop = stack.back();
        nextTop->isFaceUp = true;
        refreshSpriteView(nextTop);
    }
}

void GameScene::onDeskCardUndoRestored(CardModel* card)
{
    const int stackIndex = getDeskStackIndex(card);
    if (stackIndex < 0 || stackIndex >= static_cast<int>(m_deskStacks.size()))
    {
        return;
    }

    std::vector<CardModel*>& stack = m_deskStacks[stackIndex];
    if (!stack.empty())
    {
        CardModel* oldTop = stack.back();
        oldTop->isFaceUp = false;
        refreshSpriteView(oldTop);
    }

    card->isFaceUp = true;
    stack.push_back(card);
    refreshSpriteView(card);
}

CardSprite* GameScene::findSpriteByModel(const CardModel* card) const
{
    for (int i = 0; i < m_allCardSprites.size(); ++i)
    {
        CardSprite* sprite = m_allCardSprites.at(i);
        if (sprite != nullptr && sprite->getModel() == card)
        {
            return sprite;
        }
    }

    return nullptr;
}

void GameScene::refreshSpriteView(CardModel* card)
{
    CardSprite* sprite = findSpriteByModel(card);
    if (sprite != nullptr)
    {
        sprite->refreshView();
    }
}
