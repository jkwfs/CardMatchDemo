#include "controllers/PlayFieldController.h"
#include "services/CardRuleService.h"

namespace
{
bool isBlockingCard(const CardModel* card)
{
    return card != nullptr && card->isInPlayfield && !card->isRemoved;
}
}

bool PlayFieldController::handlePlayfieldCardClick(int cardId, GameModel& gameModel, GameView& gameView, UndoManager& undoManager)
{
    CardModel* selectedCard = gameModel.getCard(cardId);
    CardModel* trayCard = gameModel.getCard(gameModel.trayTopCardId);
    if (selectedCard == nullptr || trayCard == nullptr)
    {
        return false;
    }

    if (!selectedCard->isInPlayfield || selectedCard->isRemoved || !selectedCard->isFaceUp)
    {
        return false;
    }

    if (!CardRuleService::canMatch(selectedCard->face, trayCard->face))
    {
        return false;
    }

    UndoModel undoStep;
    undoStep.movedCardId = selectedCard->id;
    undoStep.sourceType = MoveSourceType::Playfield;
    undoStep.sourcePosition = selectedCard->currentPosition;
    undoStep.previousTrayCardId = trayCard->id;
    undoStep.trayPosition = gameView.getTrayPosition();

    trayCard->isTrayTop = false;
    trayCard->isRemoved = true;
    trayCard->currentPosition = gameView.getTrayPosition();

    selectedCard->isInPlayfield = false;
    selectedCard->isTrayTop = true;
    selectedCard->currentPosition = gameView.getTrayPosition();
    selectedCard->isRemoved = false;

    revealChildrenIfNeeded(*selectedCard, gameModel, undoStep);
    undoManager.push(undoStep);
    gameModel.trayTopCardId = selectedCard->id;
    return true;
}

void PlayFieldController::revealChildrenIfNeeded(const CardModel& removedCard, GameModel& gameModel, UndoModel& undoStep)
{
    for (int childId : removedCard.coversIds)
    {
        CardModel* child = gameModel.getCard(childId);
        if (child == nullptr || child->isRemoved)
        {
            continue;
        }

        bool allCleared = true;
        for (int blockerId : child->coveredByIds)
        {
            const CardModel* blocker = gameModel.getCard(blockerId);
            if (isBlockingCard(blocker))
            {
                allCleared = false;
                break;
            }
        }

        if (allCleared && !child->isFaceUp)
        {
            child->isFaceUp = true;
            undoStep.revealedCardIds.push_back(child->id);
        }
    }
}
