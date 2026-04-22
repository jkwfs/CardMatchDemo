#pragma once

#include "cocos2d.h"
#include <vector>

/**
 * @brief 花色类型。
 */
enum CardSuitType
{
    CST_NONE = -1,
    CST_CLUBS,
    CST_DIAMONDS,
    CST_HEARTS,
    CST_SPADES,
    CST_NUM_CARD_SUIT_TYPES
};

/**
 * @brief 点数类型。
 */
enum CardFaceType
{
    CFT_NONE = -1,
    CFT_ACE,
    CFT_TWO,
    CFT_THREE,
    CFT_FOUR,
    CFT_FIVE,
    CFT_SIX,
    CFT_SEVEN,
    CFT_EIGHT,
    CFT_NINE,
    CFT_TEN,
    CFT_JACK,
    CFT_QUEEN,
    CFT_KING,
    CFT_NUM_CARD_FACE_TYPES
};

/**
 * @brief 运行时卡牌数据模型。
 *
 * 该类只保存动态状态，不处理业务逻辑。
 */
struct CardModel
{
    /** 卡牌唯一ID。 */
    int id = -1;

    /** 点数。 */
    CardFaceType face = CFT_NONE;

    /** 花色。 */
    CardSuitType suit = CST_NONE;

    /** 初始位置。 */
    cocos2d::Vec2 originalPosition = cocos2d::Vec2::ZERO;

    /** 当前逻辑位置。 */
    cocos2d::Vec2 currentPosition = cocos2d::Vec2::ZERO;

    /** 是否属于桌面主牌区。 */
    bool isInPlayfield = false;

    /** 是否属于手牌区。 */
    bool isInStack = false;

    /** 是否为当前顶部牌。 */
    bool isTrayTop = false;

    /** 是否已经被临时移出来源区域。 */
    bool isRemoved = false;

    /** 是否翻开可点击。 */
    bool isFaceUp = false;

    /** 是否在手牌区可见。 */
    bool isVisibleInStack = false;

    /** 在手牌区中的初始序号。 */
    int stackIndex = -1;

    /** 遮挡它的卡牌ID列表。 */
    std::vector<int> coveredByIds;

    /** 它遮挡的卡牌ID列表。 */
    std::vector<int> coversIds;

    /**
     * @brief 序列化为ValueMap。
     */
    cocos2d::ValueMap toValueMap() const
    {
        cocos2d::ValueVector coveredByValues;
        for (int value : coveredByIds)
        {
            coveredByValues.push_back(cocos2d::Value(value));
        }

        cocos2d::ValueVector coversValues;
        for (int value : coversIds)
        {
            coversValues.push_back(cocos2d::Value(value));
        }

        cocos2d::ValueMap map;
        map["id"] = id;
        map["face"] = static_cast<int>(face);
        map["suit"] = static_cast<int>(suit);
        map["originalX"] = originalPosition.x;
        map["originalY"] = originalPosition.y;
        map["currentX"] = currentPosition.x;
        map["currentY"] = currentPosition.y;
        map["isInPlayfield"] = isInPlayfield;
        map["isInStack"] = isInStack;
        map["isTrayTop"] = isTrayTop;
        map["isRemoved"] = isRemoved;
        map["isFaceUp"] = isFaceUp;
        map["isVisibleInStack"] = isVisibleInStack;
        map["stackIndex"] = stackIndex;
        map["coveredByIds"] = coveredByValues;
        map["coversIds"] = coversValues;
        return map;
    }
};
