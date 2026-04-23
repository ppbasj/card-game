#ifndef __GAME_MANAGER_H__
#define __GAME_MANAGER_H__

#include <stack>
#include <vector>

#include "CardModel.h"

class GameManager
{
public:
    enum class ActionType
    {
        DeskClick,
        HandReplace
    };

    enum class CardArea
    {
        Desk,
        Hand,
        Reserve,
        Unknown
    };

    struct CardLocation
    {
        CardArea area;
        int index;

        CardLocation(CardArea cardArea = CardArea::Unknown, int cardIndex = -1)
        : area(cardArea)
        , index(cardIndex)
        {
        }
    };

    struct ActionRecord
    {
        ActionType type;
        CardModel* primaryCard;
        CardModel* secondaryCard;
        CardLocation primaryOldLocation;
        CardLocation secondaryOldLocation;

        ActionRecord();
        ActionRecord(ActionType actionType,
                     CardModel* mainCard,
                     const CardLocation& mainOldLocation,
                     CardModel* relatedCard = nullptr,
                     const CardLocation& relatedOldLocation = CardLocation());
    };

    static GameManager* getInstance();
    static void destroyInstance();

    bool checkMatch(const CardModel* deskCard, const CardModel* topCard) const;
    CardModel* getHandTopCard() const;
    CardModel* getReserveTopCard() const;

    bool replaceHandTopFromReserve(CardModel* selectedReserveCard, ActionRecord& outRecord);
    bool moveDeskCardToHandTop(CardModel* selectedDeskCard, ActionRecord& outRecord);
    bool restoreCardToLocation(CardModel* card, const CardLocation& location);

    std::vector<CardModel*>& getDeskCards();
    std::vector<CardModel*>& getHandCards();
    std::vector<CardModel*>& getReserveCards();

    const std::vector<CardModel*>& getDeskCards() const;
    const std::vector<CardModel*>& getHandCards() const;
    const std::vector<CardModel*>& getReserveCards() const;

    void pushActionRecord(const ActionRecord& record);
    bool canUndo() const;
    bool popActionRecord(ActionRecord& outRecord);

    CardLocation findCardLocation(const CardModel* card) const;
    void clear();

private:
    std::vector<CardModel*>* getAreaContainer(CardArea area);
    const std::vector<CardModel*>* getAreaContainer(CardArea area) const;
    bool removeCardFromCurrentArea(CardModel* card);

private:
    GameManager();
    ~GameManager();

    GameManager(const GameManager&) = delete;
    GameManager& operator=(const GameManager&) = delete;

private:
    static GameManager* s_instance;

    std::vector<CardModel*> m_deskCards;
    std::vector<CardModel*> m_handCards;
    std::vector<CardModel*> m_reserveCards;

    std::stack<ActionRecord> m_actionRecords;
};

#endif // __GAME_MANAGER_H__
