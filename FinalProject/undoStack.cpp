#include "undoStack.h"

void UndoStack::pushChange(StatChange change) {
    changes.push(change);
}

bool UndoStack::undoChange(StatChange& change) {
    if (changes.empty()) {
        return false;
    }

    change = changes.top();
    changes.pop();

    return true;
}

bool UndoStack::isEmpty() {
    return changes.empty();
}
