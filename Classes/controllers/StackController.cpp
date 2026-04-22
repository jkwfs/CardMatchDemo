#include "controllers/StackController.h"

bool StackController::handleStackCardClick(int cardId, GameModel& gameModel, GameView& gameView, UndoManager& undoManager)
{
    CardModel* selectedCard = gameModel.getCard(cardId);
    CardModel* trayCard = gameModel.getCard(gameModel.trayTopCardId);
    if (selectedCard == nullptr || trayCard == nullptr)
    {
        return false;
    }

    if (!selectedCard->isInStack || selectedCard->isRemoved || !selectedCard->isVisibleInStack)
    {
        return false;
    }

    UndoModel undoStep;
    undoStep.movedCardId = selectedCard->id;
    undoStep.sourceType = MoveSourceType::Stack;
    undoStep.sourcePosition = selectedCard->currentPosition;
    undoStep.sourceStackIndex = selectedCard->stackIndex;
    undoStep.previousTrayCardId = trayCard->id;
    undoStep.trayPosition = gameView.getTrayPosition();
    undoManager.push(undoStep);

    trayCard->isTrayTop = false;
    trayCard->isRemoved = true;
    trayCard->currentPosition = gameView.getTrayPosition();

    selectedCard->isInStack = false;
    selectedCard->isVisibleInStack = false;
    selectedCard->isTrayTop = true;
    selectedCard->currentPosition = gameView.getTrayPosition();
    selectedCard->isRemoved = false;

    gameModel.trayTopCardId = selectedCard->id;
    return true;
}
