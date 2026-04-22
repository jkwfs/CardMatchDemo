#include "services/GameModelFromLevelGenerator.h"
#include "configs/models/CardResConfig.h"

using namespace cocos2d;

namespace
{
Rect makeCardRect(const Vec2& position)
{
    const Size size = CardResConfig::getCardContentSize();
    return Rect(position.x - size.width * 0.5f,
                position.y - size.height * 0.5f,
                size.width,
                size.height);
}
}

GameModel GameModelFromLevelGenerator::generate(const LevelConfig& config)
{
    GameModel model;

    int nextId = 1;
    for (const CardConfig& item : config.playfieldConfigs)
    {
        CardModel card;
        card.id = nextId++;
        card.face = item.face;
        card.suit = item.suit;
        card.originalPosition = item.position;
        card.currentPosition = item.position;
        card.isInPlayfield = true;
        card.isInStack = false;
        card.isTrayTop = false;
        card.isVisibleInStack = false;
        card.isRemoved = false;
        model.playfieldCardIds.push_back(card.id);
        model.cards[card.id] = card;
    }

    const Vec2 stackStart(180.0f, 250.0f);
    const float stackSpacingX = 120.0f;
    for (int i = 0; i < static_cast<int>(config.stackConfigs.size()); ++i)
    {
        const CardConfig& item = config.stackConfigs[i];
        CardModel card;
        card.id = nextId++;
        card.face = item.face;
        card.suit = item.suit;
        card.isInPlayfield = false;
        card.isInStack = true;
        card.isRemoved = false;
        card.stackIndex = i;

        if (i == static_cast<int>(config.stackConfigs.size()) - 1)
        {
            card.originalPosition = Vec2(540.0f, 270.0f);
            card.currentPosition = card.originalPosition;
            card.isTrayTop = true;
            card.isInStack = false;
            card.isVisibleInStack = false;
            model.trayTopCardId = card.id;
        }
        else
        {
            card.originalPosition = Vec2(stackStart.x + stackSpacingX * i, stackStart.y);
            card.currentPosition = card.originalPosition;
            card.isTrayTop = false;
            card.isVisibleInStack = true;
            model.stackCardIds.push_back(card.id);
        }

        model.cards[card.id] = card;
    }

    buildCoverRelations(model);

    for (int cardId : model.playfieldCardIds)
    {
        CardModel* card = model.getCard(cardId);
        if (card != nullptr)
        {
            card->isFaceUp = card->coveredByIds.empty();
        }
    }

    return model;
}

void GameModelFromLevelGenerator::buildCoverRelations(GameModel& model)
{
    for (int lowerId : model.playfieldCardIds)
    {
        CardModel* lower = model.getCard(lowerId);
        if (lower == nullptr)
        {
            continue;
        }

        const Rect lowerRect = makeCardRect(lower->originalPosition);
        for (int upperId : model.playfieldCardIds)
        {
            if (lowerId == upperId)
            {
                continue;
            }

            CardModel* upper = model.getCard(upperId);
            if (upper == nullptr)
            {
                continue;
            }

            if (upper->originalPosition.y <= lower->originalPosition.y)
            {
                continue;
            }

            const Rect upperRect = makeCardRect(upper->originalPosition);
            if (!lowerRect.intersectsRect(upperRect))
            {
                continue;
            }

            lower->coveredByIds.push_back(upperId);
            upper->coversIds.push_back(lowerId);
        }
    }
}
