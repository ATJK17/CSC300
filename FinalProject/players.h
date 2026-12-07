// players.h
// Player record and the Binary Search Tree that stores the roster.
#ifndef PLAYERS_H
#define PLAYERS_H

#include <string>

#include "dynamicArray.h"

struct Player {
    int id = 0;                 // unique ID / jersey number (the BST key)
    std::string name;
    std::string position;
    int points = 0;             // season totals
    int rebounds = 0;
    int assists = 0;
};

struct Node {
    Player player;
    Node* left;
    Node* right;

    Node(Player p);
};

// Binary Search Tree of players, ordered by player ID.
// Average O(log n) insert/search/delete. If IDs arrive in sorted order the
// tree degenerates into a linked list and operations become O(n); see
// runBstBenchmark() and the shuffle in loadData().
class PlayerBST {
private:
    Node* root;

    Node* insertNode(Node* current, Player player, bool& inserted);
    Node* searchNode(Node* current, int id);
    void displayInOrder(Node* current);
    void collectPlayers(Node* current, DynamicArray<Player>& players);
    void deleteTree(Node* current);
    int heightOf(Node* current);

    Node* deleteNode(Node* root, int id);
    Node* findMin(Node* root);

public:
    PlayerBST();
    ~PlayerBST();
    PlayerBST(const PlayerBST&) = delete;
    PlayerBST& operator=(const PlayerBST&) = delete;

    bool insert(Player player);
    void displayPlayers();
    void searchPlayer(int id);

    bool getPlayer(int id, Player& result);

    // Replace a player's totals (manual edit). 'previous' receives the old values.
    bool updateStats(int id, int points, int rebounds,
                     int assists, Player& previous);

    // Add a game's numbers to a player's totals. 'previous' receives the old values.
    bool addStats(int id, int points, int rebounds,
                  int assists, Player& previous);

    bool restoreStats(int id, const Player& previous);
    bool deletePlayer(int id);

    DynamicArray<Player> getAllPlayers();   // in ID order
    int height();                           // number of levels in the tree
};

// Compares BST speed with sorted vs. random IDs for growing input sizes.
void runBstBenchmark();

#endif
