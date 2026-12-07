// undoStack.cpp - Stack implementation (singly linked list, newest on top)
#include "undoStack.h"

UndoStack::UndoStack() {
    top = nullptr;
    count = 0;
}

UndoStack::~UndoStack() {
    StatChange ignored;
    while (undoChange(ignored)) {
    }
}

void UndoStack::pushChange(StatChange change) {
    top = new StackNode{change, top};
    count++;
}

bool UndoStack::undoChange(StatChange& change) {
    if (top == nullptr) {
        return false;
    }

    StackNode* node = top;
    change = node->change;
    top = node->next;

    delete node;
    count--;

    return true;
}

bool UndoStack::isEmpty() const {
    return top == nullptr;
}

int UndoStack::size() const {
    return count;
}
