// players.cpp - Binary Search Tree implementation
#include "players.h"

#include <chrono>
#include <iomanip>
#include <iostream>
#include <random>
#include <utility>

using namespace std;

Node::Node(Player p) {
    player = p;
    left = nullptr;
    right = nullptr;
}

PlayerBST::PlayerBST() {
    root = nullptr;
}

PlayerBST::~PlayerBST() {
    deleteTree(root);
}

// ---------- private helpers ----------

// Insert by ID. Duplicate IDs are ignored (inserted stays false).
// O(h) where h is the tree height: O(log n) balanced, O(n) worst case.
Node* PlayerBST::insertNode(Node* current, Player player,
                            bool& inserted) {
    if (current == nullptr) {
        inserted = true;
        return new Node(player);
    }

    if (player.id < current->player.id) {
        current->left = insertNode(current->left, player, inserted);
    }
    else if (player.id > current->player.id) {
        current->right = insertNode(current->right, player, inserted);
    }

    return current;
}

// Follow left/right by comparing IDs. O(h)
Node* PlayerBST::searchNode(Node* current, int id) {
    if (current == nullptr || current->player.id == id) {
        return current;
    }

    if (id < current->player.id) {
        return searchNode(current->left, id);
    }

    return searchNode(current->right, id);
}

// In-order traversal (left, node, right) visits players sorted by ID. O(n)
void PlayerBST::displayInOrder(Node* current) {
    if (current == nullptr) {
        return;
    }

    displayInOrder(current->left);

    cout << "\nID: " << current->player.id;
    cout << "\nName: " << current->player.name;
    cout << "\nPosition: " << current->player.position;
    cout << "\nPoints: " << current->player.points;
    cout << "\nRebounds: " << current->player.rebounds;
    cout << "\nAssists: " << current->player.assists;
    cout << "\n-------------------------\n";

    displayInOrder(current->right);
}

void PlayerBST::collectPlayers(Node* current,
                               DynamicArray<Player>& players) {
    if (current == nullptr) {
        return;
    }

    collectPlayers(current->left, players);
    players.pushBack(current->player);
    collectPlayers(current->right, players);
}

void PlayerBST::deleteTree(Node* current) {
    if (current == nullptr) {
        return;
    }

    deleteTree(current->left);
    deleteTree(current->right);
    delete current;
}

int PlayerBST::heightOf(Node* current) {
    if (current == nullptr) {
        return 0;
    }

    int leftHeight = heightOf(current->left);
    int rightHeight = heightOf(current->right);

    return 1 + (leftHeight > rightHeight ? leftHeight : rightHeight);
}

Node* PlayerBST::findMin(Node* root) {
    while (root && root->left != nullptr) {
        root = root->left;
    }

    return root;
}

// Delete by ID. Handles the three classic cases. O(h)
Node* PlayerBST::deleteNode(Node* root, int id) {

    if (root == nullptr) {
        return nullptr;
    }

    if (id < root->player.id) {
        root->left = deleteNode(root->left, id);
    }

    else if (id > root->player.id) {
        root->right = deleteNode(root->right, id);
    }

    else {

        // Case 1: No children
        if (root->left == nullptr && root->right == nullptr) {
            delete root;
            return nullptr;
        }

        // Case 2: One child
        else if (root->left == nullptr) {
            Node* temp = root->right;
            delete root;
            return temp;
        }

        else if (root->right == nullptr) {
            Node* temp = root->left;
            delete root;
            return temp;
        }

        // Case 3: Two children - copy in the in-order successor, then
        // delete that successor from the right subtree
        else {
            Node* temp = findMin(root->right);

            root->player = temp->player;

            root->right = deleteNode(root->right, temp->player.id);
        }
    }

    return root;
}

// ---------- public interface ----------

bool PlayerBST::insert(Player player) {
    bool inserted = false;
    root = insertNode(root, player, inserted);
    return inserted;
}

void PlayerBST::displayPlayers() {
    if (root == nullptr) {
        cout << "\nNo players have been added yet.\n";
        return;
    }

    cout << "\n========== TEAM ROSTER ==========\n";
    displayInOrder(root);
}

void PlayerBST::searchPlayer(int id) {
    Player result;

    if (!getPlayer(id, result)) {
        cout << "\nPlayer not found.\n";
        return;
    }

    cout << "\nPlayer Found!";
    cout << "\nID: " << result.id;
    cout << "\nName: " << result.name;
    cout << "\nPosition: " << result.position;
    cout << "\nPoints: " << result.points;
    cout << "\nRebounds: " << result.rebounds;
    cout << "\nAssists: " << result.assists << "\n";
}

bool PlayerBST::getPlayer(int id, Player& result) {
    Node* found = searchNode(root, id);

    if (found == nullptr) {
        return false;
    }

    result = found->player;
    return true;
}

bool PlayerBST::updateStats(int id, int points, int rebounds,
                            int assists, Player& previous) {
    Node* found = searchNode(root, id);

    if (found == nullptr) {
        return false;
    }

    previous = found->player;

    found->player.points = points;
    found->player.rebounds = rebounds;
    found->player.assists = assists;

    return true;
}

bool PlayerBST::addStats(int id, int points, int rebounds,
                         int assists, Player& previous) {
    Node* found = searchNode(root, id);

    if (found == nullptr) {
        return false;
    }

    previous = found->player;

    found->player.points += points;
    found->player.rebounds += rebounds;
    found->player.assists += assists;

    return true;
}

bool PlayerBST::restoreStats(int id, const Player& previous) {
    Node* found = searchNode(root, id);

    if (found == nullptr) {
        return false;
    }

    found->player.points = previous.points;
    found->player.rebounds = previous.rebounds;
    found->player.assists = previous.assists;

    return true;
}

bool PlayerBST::deletePlayer(int id) {

    if (searchNode(root, id) == nullptr) {
        return false;
    }

    root = deleteNode(root, id);

    return true;
}

DynamicArray<Player> PlayerBST::getAllPlayers() {
    DynamicArray<Player> players;
    collectPlayers(root, players);
    return players;
}

int PlayerBST::height() {
    return heightOf(root);
}

// ---------- performance demo ----------

namespace {

struct BenchResult {
    double milliseconds;
    int height;
};

// Insert every ID, then search for every ID, and time the whole thing.
BenchResult measure(const DynamicArray<int>& ids) {
    PlayerBST tree;

    auto start = chrono::steady_clock::now();

    for (int id : ids) {
        Player p;
        p.id = id;
        tree.insert(p);
    }

    for (int id : ids) {
        Player ignored;
        tree.getPlayer(id, ignored);
    }

    auto stop = chrono::steady_clock::now();

    return {chrono::duration<double, milli>(stop - start).count(),
            tree.height()};
}

}  // namespace

void runBstBenchmark() {
    const int sizes[] = {1000, 2000, 4000, 8000};
    mt19937 rng(12345);   // fixed seed so results are repeatable

    cout << "\nBST performance: insert N players, then search for all N\n"
         << left << setw(8) << "N"
         << setw(26) << "Sorted IDs (ms / height)"
         << "Random IDs (ms / height)\n"
         << string(60, '-') << '\n';

    for (int n : sizes) {
        DynamicArray<int> sorted;
        for (int i = 1; i <= n; i++) {
            sorted.pushBack(i);
        }

        DynamicArray<int> shuffled = sorted;
        for (int i = n - 1; i > 0; i--) {
            uniform_int_distribution<int> pick(0, i);
            swap(shuffled[i], shuffled[pick(rng)]);
        }

        BenchResult a = measure(sorted);
        BenchResult b = measure(shuffled);

        cout << left << setw(8) << n << fixed << setprecision(2)
             << setw(11) << a.milliseconds << setw(15) << a.height
             << setw(11) << b.milliseconds << b.height << '\n';
    }

    cout << "\nSorted input turns the tree into a linked list (height = N), so each\n"
         << "operation costs O(N). Random input keeps the height near log2(N).\n";
}
