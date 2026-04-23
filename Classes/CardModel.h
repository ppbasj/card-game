#ifndef __CARD_MODEL_H__
#define __CARD_MODEL_H__

class CardModel
{
public:
    CardModel();
    CardModel(int cardValue, int cardSuit, bool faceUp = false);

    int value;
    int suit;
    bool isFaceUp;
};

#endif // __CARD_MODEL_H__
