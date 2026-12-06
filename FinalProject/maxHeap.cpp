#include "maxHeap.h"
#include <iostream>
#include <algorithm>

using namespace std;

void MaxHeap::heapifyUp(int index) {
    while (index > 0) {
        int parent = (index - 1) / 2;

        if (heap[index].points > heap[parent].points) {
            swap(heap[index], heap[parent]);
            index = parent;
        }
        else {
            break;
        }
    }
}

void MaxHeap::heapifyDown(int index) {
    int size = heap.size();

    while (true) {
        int largest = index;
        int left = 2 * index + 1;
        int right = 2 * index + 2;

        if (left < size &&
            heap[left].points > heap[largest].points) {
            largest = left;
        }

        if (right < size &&
            heap[right].points > heap[largest].points) {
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
    heap.push_back(player);
    heapifyUp(static_cast<int>(heap.size()) - 1);
}

Player MaxHeap::removeMax() {
    if (heap.empty()) {
        return Player{};
    }

    Player highest = heap[0];

    heap[0] = heap.back();
    heap.pop_back();

    if (!heap.empty()) {
        heapifyDown(0);
    }

    return highest;
}

void MaxHeap::displayRankings() {
    if (heap.empty()) {
        cout << "\nNo players available for ranking.\n";
        return;
    }

    cout << "\n========== PLAYER POINTS RANKINGS ==========\n";

    int rank = 1;

    while (!heap.empty()) {
        Player player = removeMax();

        cout << "\nRank #" << rank;
        cout << "\nName: " << player.name;
        cout << "\nPoints: " << player.points;
        cout << "\n-------------------------\n";

        rank++;
    }
}
