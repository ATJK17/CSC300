#ifndef MAXHEAP_H
#define MAXHEAP_H

#include "players.h"
#include <vector>

class MaxHeap {
private:
    std::vector<Player> heap;

    void heapifyUp(int index);
    void heapifyDown(int index);

public:
    void insert(Player player);
    Player removeMax();
    void displayRankings();
};

#endif