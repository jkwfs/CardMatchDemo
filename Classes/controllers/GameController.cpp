#include "controllers/GameController.h"
#include "configs/loaders/LevelConfigLoader.h"
#include "services/GameModelFromLevelGenerator.h"

using namespace cocos2d;

bool GameController::init(Node* parent)
{
    _parent = parent;
    return _parent != nullptr;
}

bool GameController::startGame(const std::string& levelFilePath)
{
    if (_parent == nullptr)
    {
        return false;
    }

    LevelConfig levelConfig;
    if (!LevelConfigLoader::loadFromFile(levelFilePath, levelConfig))
    {
        showHint("关卡加载失败");
        return false;
    }

    _undoManager.reset();
    _gameModel = GameModelFromLevelGenerator::generate(levelConfig);

    if (_gameView != nullptr)
    {
        _gameView->removeFromParent();
        _gameView = nullptr;
    }

    _gameView = GameView::create(_gameModel);
    _parent->addChild(_gameView);
    bindViewEvents();
    _gameView->refresh(_gameModel);
    return true;
}

void GameController::bindViewEvents()
{
    _gameView->setCardClickCallback([this](int cardId)
    {
        this->handleCardClick(cardId);
    });

    _gameView->setUndoClickCallback([this]()
    {
        this->handleUndoClick();
    });
}

void GameController::handleCardClick(int cardId)
{
    if (_isAnimating || _gameView == nullptr)
    {
        return;
    }

    CardModel* card = _gameModel.getCard(cardId);
    if (card == nullptr)
    {
        return;
    }

    const Vec2 sourcePosition = card->currentPosition;
    bool handled = false;
    if (card->isInStack)
    {
        handled = _stackController.handleStackCardClick(cardId, _gameModel, *_gameView, _undoManager);
    }
    else if (card->isInPlayfield)
    {
        handled = _playFieldController.handlePlayfieldCardClick(cardId, _gameModel, *_gameView, _undoManager);
    }

    if (!handled)
    {
        return;
    }

    _isAnimating = true;
    _gameView->playMoveToTray(cardId, sourcePosition, [this]()
    {
        this->finishMoveAnimation();
    });
}

void GameController::handleUndoClick()
{
    if (_isAnimating || _gameView == nullptr)
    {
        return;
    }

    UndoModel undoStep;
    if (!_undoManager.pop(undoStep))
    {
        showHint("没有可回退记录");
        return;
    }

    CardModel* movedCard = _gameModel.getCard(undoStep.movedCardId);
    CardModel* previousTrayCard = _gameModel.getCard(undoStep.previousTrayCardId);
    if (movedCard == nullptr || previousTrayCard == nullptr)
    {
        return;
    }

    _isAnimating = true;

    movedCard->isTrayTop = false;
    movedCard->isRemoved = false;
    movedCard->currentPosition = undoStep.sourcePosition;

    if (undoStep.sourceType == MoveSourceType::Stack)
    {
        movedCard->isInStack = true;
        movedCard->isVisibleInStack = true;
    }
    else
    {
        movedCard->isInPlayfield = true;
        movedCard->isFaceUp = true;
    }

    previousTrayCard->isRemoved = false;
    previousTrayCard->isTrayTop = true;
    previousTrayCard->currentPosition = undoStep.trayPosition;
    previousTrayCard->isInPlayfield = false;
    previousTrayCard->isInStack = false;
    previousTrayCard->isVisibleInStack = false;

    for (int revealedId : undoStep.revealedCardIds)
    {
        CardModel* revealedCard = _gameModel.getCard(revealedId);
        if (revealedCard != nullptr)
        {
            revealedCard->isFaceUp = false;
        }
    }

    _gameModel.trayTopCardId = previousTrayCard->id;

    _gameView->playMoveBack(undoStep.movedCardId, undoStep.sourcePosition, [this]()
    {
        this->finishMoveAnimation();
    });
}

void GameController::finishMoveAnimation()
{
    _isAnimating = false;
    if (_gameView != nullptr)
    {
        _gameView->refresh(_gameModel);
    }
}

void GameController::showHint(const std::string& text)
{
    if (_parent == nullptr)
    {
        return;
    }

    auto* label = Label::createWithSystemFont(text, "Microsoft YaHei", 36);
    label->setPosition(Vec2(540.0f, 1700.0f));
    label->setColor(Color3B::WHITE);
    label->enableOutline(Color4B::BLACK, 2);
    _parent->addChild(label, 9999);
    label->runAction(Sequence::create(FadeIn::create(0.05f),
                                      DelayTime::create(0.8f),
                                      FadeOut::create(0.25f),
                                      RemoveSelf::create(),
                                      nullptr));
}
