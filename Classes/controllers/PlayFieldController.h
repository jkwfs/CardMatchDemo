#pragma once

#include "managers/UndoManager.h"
#include "models/GameModel.h"
#include "views/GameView.h"

/**
 * @brief 主牌区控制器。
 *
 * 负责处理桌面牌点击、匹配规则和翻牌逻辑。
 */
class PlayFieldController
{
public:
    /**
     * @brief 处理主牌区卡牌点击。
     * @return 成功触发移动则返回true。
     */
    bool handlePlayfieldCardClick(int cardId, GameModel& gameModel, GameView& gameView, UndoManager& undoManager);

private:
    void revealChildrenIfNeeded(const CardModel& removedCard, GameModel& gameModel, UndoModel& undoStep);
};
