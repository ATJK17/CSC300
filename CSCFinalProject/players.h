#ifndef PLAYERS_H
#define PLAYERS_H

#include <string>
#include <vector>

struct Player {
    int id;
    std::string name;
    std::string position;
    int points = 0;
    int rebounds = 0;
    int assists = 0;
};

struct Node {
    Player player;
    Node* left;
    Node* right;

    Node(Player p);
};

class PlayerBST {
private:
    Node* root;

    Node* insertNode(Node* current, Player player, bool& inserted);
    Node* searchNode(Node* current, int id);
    void displayInOrder(Node* current);
    void collectPlayers(Node* current, std::vector<Player>& players);
    void deleteTree(Node* current);

    Node* deleteNode(Node* root, int id);
    Node* findMin(Node* root);

public:
    PlayerBST();
    ~PlayerBST();

    bool insert(Player player);
    void displayPlayers();
    void searchPlayer(int id);

    bool getPlayer(int id, Player& result);
    bool updateStats(int id, int points, int rebounds,
                     int assists, Player& previous);
    bool restoreStats(int id, const Player& previous);
    bool deletePlayer(int id);

    std::vector<Player> getAllPlayers();
};

#endif
