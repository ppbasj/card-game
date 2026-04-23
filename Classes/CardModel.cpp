#include "CardModel.h"

CardModel::CardModel()
: value(1)
, suit(0)
, isFaceUp(false)
{
}

CardModel::CardModel(int cardValue, int cardSuit, bool faceUp)
: value(cardValue)
, suit(cardSuit)
, isFaceUp(faceUp)
{
}
