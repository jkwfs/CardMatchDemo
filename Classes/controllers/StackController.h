#pragma once

#include "managers/UndoManager.h"
#include "models/GameModel.h"
#include "views/GameView.h"

/**
 * @brief 手牌区控制器。
 *
 * 负责处理手牌区卡牌点击替换顶部牌的逻辑。
 */
class StackController
{
public:
    /**
     * @brief 处理手牌区卡牌点击。
     * @return 成功触发移动则返回true。
     */
    bool handleStackCardClick(int cardId, GameModel& gameModel, GameView& gameView, UndoManager& undoManager);
};
