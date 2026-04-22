#include "views/CardView.h"
#include "configs/models/CardResConfig.h"

using namespace cocos2d;

CardView* CardView::create(const CardModel& model)
{
    CardView* node = new (std::nothrow) CardView();
    if (node != nullptr && node->initWithModel(model))
    {
        node->autorelease();
        return node;
    }

    delete node;
    return nullptr;
}

void CardView::refresh(const CardModel& model)
{
    _model = model;
    updateVisual();
    stopAllActions();
    setPosition(model.currentPosition);
}

void CardView::setClickCallback(const std::function<void(int)>& callback)
{
    _clickCallback = callback;
}

int CardView::getCardId() const
{
    return _model.id;
}

bool CardView::initWithModel(const CardModel& model)
{
    if (!Node::init())
    {
        return false;
    }

    _model = model;
    const Size size = CardResConfig::getCardContentSize();
    setContentSize(size);
    setAnchorPoint(Vec2(0.5f, 0.5f));
    setPosition(model.currentPosition);

    buildUI();
    registerTouch();
    updateVisual();
    return true;
}

void CardView::buildUI()
{
    _background = Sprite::create(CardResConfig::getCardBackgroundPath());
    _background->setPosition(getContentSize() * 0.5f);
    addChild(_background);

    _smallNumber = Sprite::create();
    _smallNumber->setAnchorPoint(Vec2(0.0f, 1.0f));
    _smallNumber->setPosition(Vec2(18.0f, getContentSize().height - 15.0f));
    addChild(_smallNumber, 1);

    _suitIcon = Sprite::create();
    _suitIcon->setAnchorPoint(Vec2(0.0f, 1.0f));
    _suitIcon->setPosition(Vec2(18.0f, getContentSize().height - 60.0f));
    addChild(_suitIcon, 1);

    _bigNumber = Sprite::create();
    _bigNumber->setPosition(Vec2(getContentSize().width * 0.52f, getContentSize().height * 0.42f));
    addChild(_bigNumber, 1);
}

void CardView::updateVisual()
{
    const bool shouldShowFront = _model.isFaceUp || _model.isTrayTop || _model.isInStack;

    _smallNumber->setTexture(CardResConfig::getSmallNumberPath(_model.face, _model.suit));
    _bigNumber->setTexture(CardResConfig::getBigNumberPath(_model.face, _model.suit));
    _suitIcon->setTexture(CardResConfig::getSuitPath(_model.suit));

    _smallNumber->setVisible(shouldShowFront);
    _bigNumber->setVisible(shouldShowFront);
    _suitIcon->setVisible(shouldShowFront);
    _background->setColor(shouldShowFront ? Color3B::WHITE : Color3B(70, 120, 230));

    setVisible(!_model.isRemoved);
    setOpacity(255);
    setLocalZOrder(static_cast<int>(_model.currentPosition.y));
}

void CardView::registerTouch()
{
    auto* listener = EventListenerTouchOneByOne::create();
    listener->setSwallowTouches(false);

    listener->onTouchBegan = [this](Touch* touch, Event*)
    {
        if (!isVisible())
        {
            return false;
        }

        const Vec2 worldPoint = touch->getLocation();
        return this->getBoundingBox().containsPoint(worldPoint);
    };

    listener->onTouchEnded = [this](Touch* touch, Event*)
    {
        if (!isVisible())
        {
            return;
        }

        const Vec2 worldPoint = touch->getLocation();
        if (!this->getBoundingBox().containsPoint(worldPoint))
        {
            return;
        }

        if (_clickCallback)
        {
            _clickCallback(_model.id);
        }
    };

    _eventDispatcher->addEventListenerWithSceneGraphPriority(listener, this);
}
