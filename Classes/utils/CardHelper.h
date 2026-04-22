#pragma once

#include "models/CardModel.h"
#include <string>

/**
 * @brief 卡牌辅助工具。
 */
class CardHelper
{
public:
    /**
     * @brief 点数转调试字符串。
     */
    static std::string faceToString(CardFaceType face)
    {
        switch (face)
        {
        case CFT_ACE:
            return "A";
        case CFT_TWO:
            return "2";
        case CFT_THREE:
            return "3";
        case CFT_FOUR:
            return "4";
        case CFT_FIVE:
            return "5";
        case CFT_SIX:
            return "6";
        case CFT_SEVEN:
            return "7";
        case CFT_EIGHT:
            return "8";
        case CFT_NINE:
            return "9";
        case CFT_TEN:
            return "10";
        case CFT_JACK:
            return "J";
        case CFT_QUEEN:
            return "Q";
        case CFT_KING:
            return "K";
        default:
            return "?";
        }
    }
};
