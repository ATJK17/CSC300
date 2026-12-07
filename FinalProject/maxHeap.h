// maxHeap.h
// Array-based Max Heap used to rank players.
#ifndef MAXHEAP_H
#define MAXHEAP_H

#include "dynamicArray.h"
#include "players.h"

// Which statistic the heap ranks by.
enum class RankCategory { Points, Rebounds, Assists };

// insert: O(log n)    removeMax: O(log n)
// Ranking all n players = n removals = O(n log n).
// Heap keys cannot be updated in place, so main.cpp rebuilds the heap from the
// BST each time rankings are requested.
class MaxHeap {
private:
    DynamicArray<Player> heap;
    RankCategory category;

    int valueOf(const Player& player) const;
    void heapifyUp(int index);
    void heapifyDown(int index);

public:
    explicit MaxHeap(RankCategory category = RankCategory::Points);

    void insert(Player player);
    Player removeMax();
    bool isEmpty() const;
    void displayRankings();    // empties the heap
};

#endif
