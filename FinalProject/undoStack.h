// undoStack.h
// LIFO stack (linked list) that remembers recent statistic changes.
#ifndef UNDOSTACK_H
#define UNDOSTACK_H

// One player's change. A processed game changes many players at once, so its
// entries share a group: groupSize is how many entries to undo together and
// fromGame tells main.cpp to also send the game back to the schedule.
struct StatChange {
    int playerId = 0;

    int oldPoints = 0;
    int oldRebounds = 0;
    int oldAssists = 0;

    int newPoints = 0;
    int newRebounds = 0;
    int newAssists = 0;

    int groupSize = 1;
    bool fromGame = false;
};

// push: O(1)    undoChange (pop): O(1)
class UndoStack {
private:
    struct StackNode {
        StatChange change;
        StackNode* next;
    };

    StackNode* top;
    int count;

public:
    UndoStack();
    ~UndoStack();
    UndoStack(const UndoStack&) = delete;
    UndoStack& operator=(const UndoStack&) = delete;

    void pushChange(StatChange change);
    bool undoChange(StatChange& change);   // pops the newest change
    bool isEmpty() const;
    int size() const;
};

#endif
