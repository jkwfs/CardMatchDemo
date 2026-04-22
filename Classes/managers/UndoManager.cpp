#include "managers/UndoManager.h"

void UndoManager::reset()
{
    _steps.clear();
}

void UndoManager::push(const UndoModel& step)
{
    _steps.push_back(step);
}

bool UndoManager::canUndo() const
{
    return !_steps.empty();
}

bool UndoManager::pop(UndoModel& outStep)
{
    if (_steps.empty())
    {
        return false;
    }

    outStep = _steps.back();
    _steps.pop_back();
    return true;
}
