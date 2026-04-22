#pragma once

#include "configs/models/LevelConfig.h"
#include "models/GameModel.h"

/**
 * @brief 将静态关卡配置转换为运行时GameModel。
 */
class GameModelFromLevelGenerator
{
public:
    /**
     * @brief 生成游戏模型。
     */
    static GameModel generate(const LevelConfig& config);

private:
    static void buildCoverRelations(GameModel& model);
};
