#pragma once

#include "models/CardModel.h"
#include "cocos2d.h"
#include <functional>

/**
 * @brief 单张卡牌视图。
 *
 * 仅负责渲染卡牌和接收点击输入，不处理业务规则。
 */
class CardView : public cocos2d::Node
{
public:
    /**
     * @brief 创建卡牌视图。
     */
    static CardView* create(const CardModel& model);

    /**
     * @brief 使用模型刷新表现。
     */
    void refresh(const CardModel& model);

    /**
     * @brief 设置点击回调。
     */
    void setClickCallback(const std::function<void(int)>& callback);

    /**
     * @brief 获取卡牌ID。
     */
    int getCardId() const;

private:
    bool initWithModel(const CardModel& model);
    void buildUI();
    void updateVisual();
    void registerTouch();

private:
    CardModel _model;
    cocos2d::Sprite* _background = nullptr;
    cocos2d::Sprite* _bigNumber = nullptr;
    cocos2d::Sprite* _smallNumber = nullptr;
    cocos2d::Sprite* _suitIcon = nullptr;
    std::function<void(int)> _clickCallback;
};
