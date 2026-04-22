#pragma once

#include "models/GameModel.h"
#include "views/CardView.h"
#include "cocos2d.h"
#include <functional>
#include <unordered_map>

/**
 * @brief 游戏总视图。
 *
 * 负责搭建主牌区、手牌区、回退按钮，以及管理所有CardView。
 */
class GameView : public cocos2d::Layer
{
public:
    /**
     * @brief 创建游戏视图。
     */
    static GameView* create(const GameModel& model);

    /**
     * @brief 按模型刷新全部卡牌表现。
     */
    void refresh(const GameModel& model);

    /**
     * @brief 播放卡牌移动到顶部牌区动画。
     */
    void playMoveToTray(int cardId, const cocos2d::Vec2& fromPosition, const std::function<void()>& onComplete);

    /**
     * @brief 播放卡牌回退到来源位置动画。
     */
    void playMoveBack(int cardId, const cocos2d::Vec2& toPosition, const std::function<void()>& onComplete);

    /**
     * @brief 设置卡牌点击回调。
     */
    void setCardClickCallback(const std::function<void(int)>& callback);

    /**
     * @brief 设置回退按钮点击回调。
     */
    void setUndoClickCallback(const std::function<void()>& callback);

    /**
     * @brief 获取顶部牌逻辑位置。
     */
    cocos2d::Vec2 getTrayPosition() const;

    /**
     * @brief 获取指定卡牌视图。
     */
    CardView* getCardView(int cardId) const;

private:
    bool initWithModel(const GameModel& model);
    void buildLayout();
    void buildCards(const GameModel& model);
    void rebuildCardOrder(const GameModel& model);

private:
    cocos2d::LayerColor* _playfieldLayer = nullptr;
    cocos2d::LayerColor* _stackLayer = nullptr;
    cocos2d::Node* _cardRoot = nullptr;
    cocos2d::LayerColor* _undoButtonBg = nullptr;
    cocos2d::Label* _undoLabel = nullptr;
    std::unordered_map<int, CardView*> _cardViews;
    std::function<void(int)> _cardClickCallback;
    std::function<void()> _undoClickCallback;
    cocos2d::Vec2 _trayPosition = cocos2d::Vec2(540.0f, 270.0f);
};
