#pragma once

#include "controllers/GameController.h"
#include "cocos2d.h"

/**
 * @brief 游戏入口场景。
 */
class GameScene : public cocos2d::Scene
{
public:
    /**
     * @brief 创建场景。
     */
    static cocos2d::Scene* createScene();

    /**
     * @brief cocos标准初始化。
     */
    virtual bool init() override;

    CREATE_FUNC(GameScene);

private:
    GameController _gameController;
};
