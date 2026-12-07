// maxHeap.cpp - Max Heap implementation
#include "maxHeap.h"

#include <iostream>
#include <utility>

using namespace std;

MaxHeap::MaxHeap(RankCategory category) {
    this->category = category;
}

// The number the heap compares for the chosen category.
int MaxHeap::valueOf(const Player& player) const {
    switch (category) {
        case RankCategory::Rebounds: return player.rebounds;
        case RankCategory::Assists:  return player.assists;
        default:                     return player.points;
    }
}

// Move a new item up until its parent is at least as large. O(log n)
void MaxHeap::heapifyUp(int index) {
    while (index > 0) {
        int parent = (index - 1) / 2;

        if (valueOf(heap[index]) > valueOf(heap[parent])) {
            swap(heap[index], heap[parent]);
            index = parent;
        }
        else {
            break;
        }
    }
}

// Push an item down until both children are no larger. O(log n)
void MaxHeap::heapifyDown(int index) {
    int size = heap.size();

    while (true) {
        int largest = index;
        int left = 2 * index + 1;
        int right = 2 * index + 2;

        if (left < size &&
            valueOf(heap[left]) > valueOf(heap[largest])) {
            largest = left;
        }

        if (right < size &&
            valueOf(heap[right]) > valueOf(heap[largest])) {
            largest = right;
        }

        if (largest != index) {
            swap(heap[index], heap[largest]);
            index = largest;
        }
        else {
            break;
        }
    }
}

void MaxHeap::insert(Player player) {
    heap.pushBack(player);
    heapifyUp(heap.size() - 1);
}

// Remove and return the top player (the largest value). O(log n)
Player MaxHeap::removeMax() {
    if (heap.empty()) {
        return Player{};
    }

    Player highest = heap[0];

    heap[0] = heap.back();
    heap.popBack();

    if (!heap.empty()) {
        heapifyDown(0);
    }

    return highest;
}

bool MaxHeap::isEmpty() const {
    return heap.empty();
}

void MaxHeap::displayRankings() {
    if (heap.empty()) {
        cout << "\nNo players available for ranking.\n";
        return;
    }

    const char* label = "Points";
    if (category == RankCategory::Rebounds) label = "Rebounds";
    if (category == RankCategory::Assists)  label = "Assists";

    cout << "\n========== PLAYER " << label << " RANKINGS ==========\n";

    int rank = 1;

    while (!heap.empty()) {
        Player player = removeMax();

        cout << "\nRank #" << rank;
        cout << "\nName: " << player.name;
        cout << "\n" << label << ": " << valueOf(player);
        cout << "\n-------------------------\n";

        rank++;
    }
}
