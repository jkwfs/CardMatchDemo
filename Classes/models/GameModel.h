#pragma once

#include "models/CardModel.h"
#include "cocos2d.h"
#include <unordered_map>
#include <vector>

/**
 * @brief 游戏运行时总数据模型。
 *
 * 保存所有卡牌、区域关系、当前顶部牌等状态。
 */
class GameModel
{
public:
    /** 桌面主牌区卡牌ID列表。 */
    std::vector<int> playfieldCardIds;

    /** 手牌区可选卡牌ID列表。 */
    std::vector<int> stackCardIds;

    /** 所有卡牌数据。 */
    std::unordered_map<int, CardModel> cards;

    /** 当前顶部牌ID。 */
    int trayTopCardId = -1;

    /** 设计分辨率。 */
    cocos2d::Size designSize = cocos2d::Size(1080.0f, 2080.0f);

    /** 主牌区高度。 */
    float playfieldHeight = 1500.0f;

    /** 堆牌区高度。 */
    float stackAreaHeight = 580.0f;

    /**
     * @brief 根据ID读取卡牌。
     * @return 找到则返回指针，否则返回nullptr。
     */
    CardModel* getCard(int cardId)
    {
        auto it = cards.find(cardId);
        return it == cards.end() ? nullptr : &it->second;
    }

    /**
     * @brief 根据ID读取只读卡牌。
     */
    const CardModel* getCard(int cardId) const
    {
        auto it = cards.find(cardId);
        return it == cards.end() ? nullptr : &it->second;
    }

    /**
     * @brief 将运行时数据序列化为ValueMap。
     */
    cocos2d::ValueMap toValueMap() const
    {
        cocos2d::ValueVector playfieldValues;
        for (int id : playfieldCardIds)
        {
            playfieldValues.push_back(cocos2d::Value(id));
        }

        cocos2d::ValueVector stackValues;
        for (int id : stackCardIds)
        {
            stackValues.push_back(cocos2d::Value(id));
        }

        cocos2d::ValueVector cardValues;
        for (const auto& pair : cards)
        {
            cardValues.push_back(cocos2d::Value(pair.second.toValueMap()));
        }

        cocos2d::ValueMap map;
        map["trayTopCardId"] = trayTopCardId;
        map["designWidth"] = designSize.width;
        map["designHeight"] = designSize.height;
        map["playfieldHeight"] = playfieldHeight;
        map["stackAreaHeight"] = stackAreaHeight;
        map["playfieldCardIds"] = playfieldValues;
        map["stackCardIds"] = stackValues;
        map["cards"] = cardValues;
        return map;
    }
};
