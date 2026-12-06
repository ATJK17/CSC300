#ifndef UNDOSTACK_H
#define UNDOSTACK_H

#include <stack>

struct StatChange {
    int playerId;

    int oldPoints;
    int oldRebounds;
    int oldAssists;

    int newPoints;
    int newRebounds;
    int newAssists;
};

class UndoStack {
private:
    std::stack<StatChange> changes;

public:
    void pushChange(StatChange change);
    bool undoChange(StatChange& change);
    bool isEmpty();
};

#endif