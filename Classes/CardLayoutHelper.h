#ifndef __CARD_LAYOUT_HELPER_H__
#define __CARD_LAYOUT_HELPER_H__

#include "cocos2d.h"

namespace CardLayoutHelper
{
    static const float kDesignWidth = 1080.0f;
    static const float kDesignHeight = 2080.0f;
    static const float kDeskAreaHeight = 1500.0f;

    static cocos2d::Vec2 getDeskPosition(int index)
    {
        const int columns = 4;
        const float spacingX = 220.0f;
        const float spacingY = 280.0f;

        const float startX = (kDesignWidth - spacingX * (columns - 1)) * 0.5f;
        const float startY = kDesignHeight - 260.0f;

        const int row = index / columns;
        const int column = index % columns;

        return cocos2d::Vec2(startX + spacingX * column, startY - spacingY * row);
    }

    static cocos2d::Vec2 getDeskStackPosition(int stackIndex, int depth)
    {
        const float baseX = 190.0f;
        const float stackSpacingX = 230.0f;
        const float topY = 1780.0f;
        const float depthOffsetY = 92.0f;

        return cocos2d::Vec2(baseX + stackIndex * stackSpacingX, topY - depth * depthOffsetY);
    }

    static cocos2d::Vec2 getHandPosition()
    {
        return cocos2d::Vec2(kDesignWidth * 0.5f, 260.0f);
    }

    static cocos2d::Vec2 getReservePosition(int index)
    {
        return cocos2d::Vec2(190.0f + index * 42.0f, 260.0f);
    }

    static cocos2d::Vec2 getUndoButtonPosition()
    {
        return cocos2d::Vec2(kDesignWidth - 120.0f, 120.0f);
    }
}

#endif // __CARD_LAYOUT_HELPER_H__
