#pragma once

#include "models/CardModel.h"
#include "cocos2d.h"
#include <vector>

/**
 * @brief 配置中的单张卡牌定义。
 */
struct CardConfig
{
    /** 点数。 */
    CardFaceType face = CFT_NONE;

    /** 花色。 */
    CardSuitType suit = CST_NONE;

    /** 位置。 */
    cocos2d::Vec2 position = cocos2d::Vec2::ZERO;
};

/**
 * @brief 关卡静态配置。
 */
struct LevelConfig
{
    /** 主牌区卡牌配置。 */
    std::vector<CardConfig> playfieldConfigs;

    /** 手牌区卡牌配置。 */
    std::vector<CardConfig> stackConfigs;
};
