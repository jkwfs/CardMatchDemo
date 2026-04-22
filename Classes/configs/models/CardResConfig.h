#pragma once

#include "models/CardModel.h"
#include "cocos2d.h"
#include <string>

/**
 * @brief 卡牌UI资源配置。
 *
 * 负责把点数、花色转换成资源路径。
 */
class CardResConfig
{
public:
    /**
     * @brief 获取卡牌底图资源。
     */
    static std::string getCardBackgroundPath();

    /**
     * @brief 获取大号数字资源。
     */
    static std::string getBigNumberPath(CardFaceType face, CardSuitType suit);

    /**
     * @brief 获取小号数字资源。
     */
    static std::string getSmallNumberPath(CardFaceType face, CardSuitType suit);

    /**
     * @brief 获取花色图标资源。
     */
    static std::string getSuitPath(CardSuitType suit);

    /**
     * @brief 获取卡牌尺寸。
     */
    static cocos2d::Size getCardContentSize();

private:
    static std::string getFaceName(CardFaceType face);
    static bool isRedSuit(CardSuitType suit);
};
