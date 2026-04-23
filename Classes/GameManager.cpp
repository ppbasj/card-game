#include "GameManager.h"

#include <algorithm>
#include <cmath>

GameManager* GameManager::s_instance = nullptr;

GameManager::ActionRecord::ActionRecord()
: type(ActionType::DeskClick)
, primaryCard(nullptr)
, secondaryCard(nullptr)
, primaryOldLocation(CardLocation())
, secondaryOldLocation(CardLocation())
{
}

GameManager::ActionRecord::ActionRecord(ActionType actionType,
                                        CardModel* mainCard,
                                        const CardLocation& mainOldLocation,
                                        CardModel* relatedCard,
                                        const CardLocation& relatedOldLocation)
: type(actionType)
, primaryCard(mainCard)
, secondaryCard(relatedCard)
, primaryOldLocation(mainOldLocation)
, secondaryOldLocation(relatedOldLocation)
{
}

GameManager* GameManager::getInstance()
{
    if (s_instance == nullptr)
    {
        s_instance = new GameManager();
    }

    return s_instance;
}

void GameManager::destroyInstance()
{
    if (s_instance != nullptr)
    {
        delete s_instance;
        s_instance = nullptr;
    }
}

GameManager::GameManager()
{
}

GameManager::~GameManager()
{
    clear();
}

bool GameManager::checkMatch(const CardModel* deskCard, const CardModel* topCard) const
{
    if (deskCard == nullptr || topCard == nullptr)
    {
        return false;
    }

    return std::abs(deskCard->value - topCard->value) == 1;
}

CardModel* GameManager::getHandTopCard() const
{
    if (m_handCards.empty())
    {
        return nullptr;
    }

    return m_handCards.back();
}

CardModel* GameManager::getReserveTopCard() const
{
    if (m_reserveCards.empty())
    {
        return nullptr;
    }

    return m_reserveCards.back();
}

bool GameManager::replaceHandTopFromReserve(CardModel* selectedReserveCard, ActionRecord& outRecord)
{
    if (selectedReserveCard == nullptr)
    {
        return false;
    }

    const CardLocation selectedLocation = findCardLocation(selectedReserveCard);
    if (selectedLocation.area != CardArea::Reserve)
    {
        return false;
    }

    if (selectedLocation.index != static_cast<int>(m_reserveCards.size()) - 1)
    {
        return false;
    }

    CardModel* oldTopCard = getHandTopCard();
    const CardLocation oldTopLocation = findCardLocation(oldTopCard);

    auto reserveIt = m_reserveCards.begin() + selectedLocation.index;
    m_reserveCards.erase(reserveIt);

    if (oldTopCard != nullptr && !m_handCards.empty())
    {
        m_handCards.pop_back();
    }

    m_handCards.push_back(selectedReserveCard);

    outRecord = ActionRecord(ActionType::HandReplace,
                             selectedReserveCard,
                             selectedLocation,
                             oldTopCard,
                             oldTopLocation);
    pushActionRecord(outRecord);
    return true;
}

bool GameManager::moveDeskCardToHandTop(CardModel* selectedDeskCard, ActionRecord& outRecord)
{
    CardModel* handTopCard = getHandTopCard();
    if (!checkMatch(selectedDeskCard, handTopCard))
    {
        return false;
    }

    const CardLocation deskLocation = findCardLocation(selectedDeskCard);
    if (deskLocation.area != CardArea::Desk)
    {
        return false;
    }

    const CardLocation handTopLocation = findCardLocation(handTopCard);

    auto deskIt = m_deskCards.begin() + deskLocation.index;
    m_deskCards.erase(deskIt);
    m_handCards.push_back(selectedDeskCard);

    outRecord = ActionRecord(ActionType::DeskClick,
                             selectedDeskCard,
                             deskLocation,
                             handTopCard,
                             handTopLocation);
    pushActionRecord(outRecord);
    return true;
}

bool GameManager::restoreCardToLocation(CardModel* card, const CardLocation& location)
{
    if (card == nullptr || location.area == CardArea::Unknown)
    {
        return false;
    }

    std::vector<CardModel*>* target = getAreaContainer(location.area);
    if (target == nullptr)
    {
        return false;
    }

    removeCardFromCurrentArea(card);

    int insertIndex = location.index;
    if (insertIndex < 0)
    {
        insertIndex = static_cast<int>(target->size());
    }
    if (insertIndex > static_cast<int>(target->size()))
    {
        insertIndex = static_cast<int>(target->size());
    }

    target->insert(target->begin() + insertIndex, card);
    return true;
}

std::vector<CardModel*>& GameManager::getDeskCards()
{
    return m_deskCards;
}

std::vector<CardModel*>& GameManager::getHandCards()
{
    return m_handCards;
}

std::vector<CardModel*>& GameManager::getReserveCards()
{
    return m_reserveCards;
}

const std::vector<CardModel*>& GameManager::getDeskCards() const
{
    return m_deskCards;
}

const std::vector<CardModel*>& GameManager::getHandCards() const
{
    return m_handCards;
}

const std::vector<CardModel*>& GameManager::getReserveCards() const
{
    return m_reserveCards;
}

void GameManager::pushActionRecord(const ActionRecord& record)
{
    m_actionRecords.push(record);
}

bool GameManager::canUndo() const
{
    return !m_actionRecords.empty();
}

bool GameManager::popActionRecord(ActionRecord& outRecord)
{
    if (m_actionRecords.empty())
    {
        return false;
    }

    outRecord = m_actionRecords.top();
    m_actionRecords.pop();
    return true;
}

GameManager::CardLocation GameManager::findCardLocation(const CardModel* card) const
{
    if (card == nullptr)
    {
        return CardLocation();
    }

    for (int i = 0; i < static_cast<int>(m_deskCards.size()); ++i)
    {
        if (m_deskCards[i] == card)
        {
            return CardLocation(CardArea::Desk, i);
        }
    }

    for (int i = 0; i < static_cast<int>(m_handCards.size()); ++i)
    {
        if (m_handCards[i] == card)
        {
            return CardLocation(CardArea::Hand, i);
        }
    }

    for (int i = 0; i < static_cast<int>(m_reserveCards.size()); ++i)
    {
        if (m_reserveCards[i] == card)
        {
            return CardLocation(CardArea::Reserve, i);
        }
    }

    return CardLocation();
}

void GameManager::clear()
{
    m_deskCards.clear();
    m_handCards.clear();
    m_reserveCards.clear();

    while (!m_actionRecords.empty())
    {
        m_actionRecords.pop();
    }
}

std::vector<CardModel*>* GameManager::getAreaContainer(CardArea area)
{
    switch (area)
    {
    case CardArea::Desk:
        return &m_deskCards;
    case CardArea::Hand:
        return &m_handCards;
    case CardArea::Reserve:
        return &m_reserveCards;
    default:
        return nullptr;
    }
}

const std::vector<CardModel*>* GameManager::getAreaContainer(CardArea area) const
{
    switch (area)
    {
    case CardArea::Desk:
        return &m_deskCards;
    case CardArea::Hand:
        return &m_handCards;
    case CardArea::Reserve:
        return &m_reserveCards;
    default:
        return nullptr;
    }
}

bool GameManager::removeCardFromCurrentArea(CardModel* card)
{
    if (card == nullptr)
    {
        return false;
    }

    std::vector<CardModel*>* areas[] = { &m_deskCards, &m_handCards, &m_reserveCards };
    for (int i = 0; i < 3; ++i)
    {
        std::vector<CardModel*>& area = *areas[i];
        std::vector<CardModel*>::iterator it = std::find(area.begin(), area.end(), card);
        if (it != area.end())
        {
            area.erase(it);
            return true;
        }
    }

    return false;
}
