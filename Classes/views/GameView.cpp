#include "views/GameView.h"

using namespace cocos2d;
GameView* GameView::create(const GameModel& model)
{
    GameView* layer = new (std::nothrow) GameView();
    if (layer != nullptr && layer->initWithModel(model))
    {
        layer->autorelease();
        return layer;
    }

    delete layer;
    return nullptr;
}

void GameView::refresh(const GameModel& model)
{
    for (const auto& pair : model.cards)
    {
        const int cardId = pair.first;
        const CardModel& card = pair.second;
        auto it = _cardViews.find(cardId);
        if (it != _cardViews.end())
        {
            it->second->refresh(card);
        }
    }

    rebuildCardOrder(model);
}

void GameView::playMoveToTray(int cardId, const Vec2& fromPosition, const std::function<void()>& onComplete)
{
    CardView* cardView = getCardView(cardId);
    if (cardView == nullptr)
    {
        if (onComplete)
        {
            onComplete();
        }
        return;
    }

    cardView->stopAllActions();
    cardView->setVisible(true);
    cardView->setPosition(fromPosition);
    cardView->runAction(Sequence::create(MoveTo::create(0.22f, _trayPosition),
                                         CallFunc::create([onComplete]()
                                         {
                                             if (onComplete)
                                             {
                                                 onComplete();
                                             }
                                         }),
                                         nullptr));
}

void GameView::playMoveBack(int cardId, const Vec2& toPosition, const std::function<void()>& onComplete)
{
    CardView* cardView = getCardView(cardId);
    if (cardView == nullptr)
    {
        if (onComplete)
        {
            onComplete();
        }
        return;
    }

    cardView->stopAllActions();
    cardView->setVisible(true);
    cardView->runAction(Sequence::create(MoveTo::create(0.22f, toPosition),
                                         CallFunc::create([onComplete]()
                                         {
                                             if (onComplete)
                                             {
                                                 onComplete();
                                             }
                                         }),
                                         nullptr));
}

void GameView::setCardClickCallback(const std::function<void(int)>& callback)
{
    _cardClickCallback = callback;
    for (auto& pair : _cardViews)
    {
        pair.second->setClickCallback(_cardClickCallback);
    }
}

void GameView::setUndoClickCallback(const std::function<void()>& callback)
{
    _undoClickCallback = callback;
}

Vec2 GameView::getTrayPosition() const
{
    return _trayPosition;
}

CardView* GameView::getCardView(int cardId) const
{
    auto it = _cardViews.find(cardId);
    return it == _cardViews.end() ? nullptr : it->second;
}

bool GameView::initWithModel(const GameModel& model)
{
    if (!Layer::init())
    {
        return false;
    }

    buildLayout();
    buildCards(model);
    refresh(model);
    return true;
}

void GameView::buildLayout()
{
    _playfieldLayer = LayerColor::create(Color4B(183, 129, 69, 255), 1080, 1500);
    _playfieldLayer->setAnchorPoint(Vec2::ANCHOR_BOTTOM_LEFT);
    _playfieldLayer->setPosition(Vec2(0.0f, 580.0f));
    addChild(_playfieldLayer);

    _stackLayer = LayerColor::create(Color4B(150, 30, 160, 255), 1080, 580);
    _stackLayer->setAnchorPoint(Vec2::ANCHOR_BOTTOM_LEFT);
    _stackLayer->setPosition(Vec2::ZERO);
    addChild(_stackLayer);

    _cardRoot = Node::create();
    addChild(_cardRoot, 10);

    _undoButtonBg = LayerColor::create(Color4B(90, 40, 140, 255), 170.0f, 90.0f);
    _undoButtonBg->setIgnoreAnchorPointForPosition(false);
    _undoButtonBg->setAnchorPoint(Vec2(0.5f, 0.5f));
    _undoButtonBg->setPosition(Vec2(900.0f, 240.0f));
    addChild(_undoButtonBg, 20);

    _undoLabel = Label::createWithSystemFont("回退", "Microsoft YaHei", 40);
    _undoLabel->setPosition(Vec2(85.0f, 45.0f));
    _undoButtonBg->addChild(_undoLabel);

    auto* listener = EventListenerTouchOneByOne::create();
    listener->setSwallowTouches(true);
    listener->onTouchBegan = [this](Touch* touch, Event*)
    {
        if (_undoButtonBg == nullptr)
        {
            return false;
        }
        return _undoButtonBg->getBoundingBox().containsPoint(touch->getLocation());
    };
    listener->onTouchEnded = [this](Touch* touch, Event*)
    {
        if (_undoButtonBg == nullptr)
        {
            return;
        }
        if (_undoButtonBg->getBoundingBox().containsPoint(touch->getLocation()) && _undoClickCallback)
        {
            _undoClickCallback();
        }
    };
    _eventDispatcher->addEventListenerWithSceneGraphPriority(listener, _undoButtonBg);
}

void GameView::buildCards(const GameModel& model)
{
    _cardViews.clear();
    for (const auto& pair : model.cards)
    {
        CardView* cardView = CardView::create(pair.second);
        cardView->setClickCallback(_cardClickCallback);
        _cardRoot->addChild(cardView);
        _cardViews[pair.first] = cardView;
    }
}

void GameView::rebuildCardOrder(const GameModel& model)
{
    for (const auto& pair : model.cards)
    {
        auto viewIt = _cardViews.find(pair.first);
        if (viewIt == _cardViews.end())
        {
            continue;
        }

        int zOrder = static_cast<int>(pair.second.currentPosition.y);
        if (pair.second.isTrayTop)
        {
            zOrder = 10000;
        }
        viewIt->second->setLocalZOrder(zOrder);
    }
}
