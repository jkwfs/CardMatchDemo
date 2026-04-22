#pragma once

#include "models/UndoModel.h"
#include <vector>

/**
 * @brief 回退管理器。
 *
 * 作为Controller成员持有，用于管理多步撤销栈。
 */
class UndoManager
{
public:
    /**
     * @brief 初始化并清空历史记录。
     */
    void reset();

    /**
     * @brief 压入一条回退记录。
     */
    void push(const UndoModel& step);

    /**
     * @brief 是否存在可回退记录。
     */
    bool canUndo() const;

    /**
     * @brief 弹出一条回退记录。
     */
    bool pop(UndoModel& outStep);

private:
    std::vector<UndoModel> _steps;
};
