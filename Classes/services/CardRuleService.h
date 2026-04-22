#pragma once

#include "models/CardModel.h"
#include <cmath>

/**
 * @brief 卡牌规则服务。
 *
 * 无状态工具类，只负责判定点数是否可匹配。
 */
class CardRuleService
{
public:
    /**
     * @brief 判断两张牌点数差是否为1。
     */
    static bool canMatch(CardFaceType source, CardFaceType trayTop)
    {
        return std::abs(static_cast<int>(source) - static_cast<int>(trayTop)) == 1;
    }
};
