#pragma once

#include "cocos2d.h"
#include <vector>

/**
 * @brief 卡牌移动来源类型。
 */
enum class MoveSourceType
{
    Stack,
    Playfield
};

/**
 * @brief 单次回退记录。
 *
 * 用于恢复一次“来源卡牌替换顶部牌”的完整状态。
 */
struct UndoModel
{
    /** 被移动到顶部牌区的卡牌ID。 */
    int movedCardId = -1;

    /** 移动来源。 */
    MoveSourceType sourceType = MoveSourceType::Stack;

    /** 移动前来源位置。 */
    cocos2d::Vec2 sourcePosition = cocos2d::Vec2::ZERO;

    /** 来源为手牌区时，对应的原始索引。 */
    int sourceStackIndex = -1;

    /** 替换前的顶部牌ID。 */
    int previousTrayCardId = -1;

    /** 替换前顶部牌的位置。 */
    cocos2d::Vec2 trayPosition = cocos2d::Vec2::ZERO;

    /** 当前操作中因为移除上层牌而翻开的卡牌ID集合。 */
    std::vector<int> revealedCardIds;
};
