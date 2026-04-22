#include "GameScene.h"

using namespace cocos2d;

Scene* GameScene::createScene()
{
    return GameScene::create();
}

bool GameScene::init()
{
    if (!Scene::init())
    {
        return false;
    }

    if (!_gameController.init(this))
    {
        return false;
    }

    return _gameController.startGame("levels/level_1.json");
}
