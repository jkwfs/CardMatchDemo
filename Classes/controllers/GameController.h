#pragma once

#include "configs/models/LevelConfig.h"
#include "controllers/PlayFieldController.h"
#include "controllers/StackController.h"
#include "managers/UndoManager.h"
#include "models/GameModel.h"
#include "views/GameView.h"
#include "cocos2d.h"
#include <memory>
#include <string>

/**
 * @brief 游戏总控制器。
 *
 * 负责初始化关卡、组织子控制器、协调Model和View，以及处理回退。
 */
class GameController
{
public:
    /**
     * @brief 初始化控制器并创建视图。
     * @param parent 承载GameView的父节点。
     */
    bool init(cocos2d::Node* parent);

    /**
     * @brief 启动游戏并加载关卡。
     */
    bool startGame(const std::string& levelFilePath);

private:
    void bindViewEvents();
    void handleCardClick(int cardId);
    void handleUndoClick();
    void finishMoveAnimation();
    void showHint(const std::string& text);

private:
    cocos2d::Node* _parent = nullptr;
    GameModel _gameModel;
    GameView* _gameView = nullptr;
    StackController _stackController;
    PlayFieldController _playFieldController;
    UndoManager _undoManager;
    bool _isAnimating = false;
};
