#include "players.h"
#include <iostream>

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

Node* PlayerBST::searchNode(Node* current, int id) {
    if (current == nullptr || current->player.id == id) {
        return current;
    }

    if (id < current->player.id) {
        return searchNode(current->left, id);
    }

    return searchNode(current->right, id);
}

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
                               vector<Player>& players) {
    if (current == nullptr) {
        return;
    }

    collectPlayers(current->left, players);
    players.push_back(current->player);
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

Node* PlayerBST::findMin(Node* root) {
    while (root && root->left != nullptr) {
        root = root->left;
    }

    return root;
}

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

        // Case 3: Two children
        else {
            Node* temp = findMin(root->right);

            root->player = temp->player;

            root->right = deleteNode(root->right, temp->player.id);
        }
    }

    return root;
}

bool PlayerBST::deletePlayer(int id) {

    Player result;

    if (!getPlayer(id, result)) {
        return false;
    }

    root = deleteNode(root, id);

    return true;
}

vector<Player> PlayerBST::getAllPlayers() {
    vector<Player> players;
    collectPlayers(root, players);
    return players;
}
