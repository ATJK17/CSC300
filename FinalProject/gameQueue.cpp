// gameQueue.cpp - Queue implementation and game processing
#include "gameQueue.h"

#include <iostream>

#include "input.h"

using namespace std;

GameQueue::GameQueue() {
    head = nullptr;
    tail = nullptr;
    count = 0;
}

GameQueue::~GameQueue() {
    Game ignored;
    while (dequeue(ignored)) {
    }
}

// Add to the back of the line. O(1)
void GameQueue::addGame(const Game& game) {
    QueueNode* node = new QueueNode{game, nullptr};

    if (tail == nullptr) {
        head = node;
    }
    else {
        tail->next = node;
    }

    tail = node;
    count++;
}

// Remove from the front of the line. O(1)
bool GameQueue::dequeue(Game& out) {
    if (head == nullptr) {
        return false;
    }

    QueueNode* node = head;
    out = node->game;
    head = node->next;

    if (head == nullptr) {
        tail = nullptr;
    }

    delete node;
    count--;

    return true;
}

bool GameQueue::isEmpty() const {
    return head == nullptr;
}

int GameQueue::size() const {
    return count;
}

// Walk the list without changing it. O(n)
void GameQueue::displaySchedule() const {
    if (head == nullptr) {
        cout << "\nNo upcoming games scheduled.\n";
        return;
    }

    cout << "\n========== GAME SCHEDULE ==========\n";

    int number = 1;

    for (QueueNode* current = head; current != nullptr; current = current->next) {
        cout << "\nGame #" << number;
        cout << "\nOpponent: " << current->game.opponent;
        cout << "\nDate: " << current->game.date;
        cout << "\nLocation: " << current->game.location;
        cout << "\n-------------------------\n";

        number++;
    }
}

void GameQueue::processNextGame(PlayerBST& players, UndoStack& undoStack) {

    if (head == nullptr) {
        cout << "No upcoming games to process.\n";
        return;
    }

    DynamicArray<Player> roster = players.getAllPlayers();

    if (roster.empty()) {
        cout << "Cannot process game. No players registered.\n";
        return;
    }

    // Look at the next game without removing it yet.
    Game currentGame = head->game;
    currentGame.playerStats.clear();
    currentGame.result = "";

    cout << "\nProcessing game against "
         << currentGame.opponent << "\n";

    // Step 1: gather every answer first. Nothing is changed until all of the
    // input is valid, so a mistake cannot leave half a game recorded.
    for (const Player& player : roster) {

        PlayerGameStats stats;

        stats.playerId = player.id;
        stats.playerName = player.name;

        stats.played = readYesNo("\nDid " + player.name + " play? (y/n): ");

        if (stats.played) {
            stats.points = readInt("Points: ", 0, 200);
            stats.rebounds = readInt("Rebounds: ", 0, 100);
            stats.assists = readInt("Assists: ", 0, 100);
        }
        else {
            cout << player.name << " recorded as DNP.\n";
        }

        currentGame.playerStats.pushBack(stats);
    }

    bool won = readYesNo("\nDid your team win? (y/n): ");
    currentGame.result = won ? "WIN" : "LOSS";

    // Step 2: add the game's numbers to each player's season totals and
    // remember the old values so the whole game can be undone.
    DynamicArray<StatChange> changes;

    for (const PlayerGameStats& stats : currentGame.playerStats) {
        Player previous;

        if (!players.addStats(stats.playerId, stats.points,
                              stats.rebounds, stats.assists, previous)) {
            continue;
        }

        StatChange change;

        change.playerId = stats.playerId;
        change.oldPoints = previous.points;
        change.oldRebounds = previous.rebounds;
        change.oldAssists = previous.assists;
        change.newPoints = previous.points + stats.points;
        change.newRebounds = previous.rebounds + stats.rebounds;
        change.newAssists = previous.assists + stats.assists;
        change.fromGame = true;

        changes.pushBack(change);
    }

    for (StatChange& change : changes) {
        change.groupSize = changes.size();
        undoStack.pushChange(change);
    }

    // Step 3: move the game from the schedule to the completed list.
    completedGames.pushBack(currentGame);

    Game removed;
    dequeue(removed);

    cout << "\nGame successfully processed!\n";
    cout << "Final statistical summary:\n";

    int totalPoints = 0;
    int totalRebounds = 0;
    int totalAssists = 0;

    for (const PlayerGameStats& stats : currentGame.playerStats) {
        totalPoints += stats.points;
        totalRebounds += stats.rebounds;
        totalAssists += stats.assists;
    }

    cout << "Team Points: " << totalPoints << endl;
    cout << "Team Rebounds: " << totalRebounds << endl;
    cout << "Team Assists: " << totalAssists << endl;
}

// Put the newest finished game back at the front of the queue. O(1)
bool GameQueue::undoLastCompletedGame() {
    if (completedGames.empty()) {
        return false;
    }

    Game game = completedGames.back();
    completedGames.popBack();

    game.playerStats.clear();
    game.result = "";

    QueueNode* node = new QueueNode{game, head};
    head = node;

    if (tail == nullptr) {
        tail = node;
    }

    count++;
    return true;
}

void GameQueue::displayCompletedGames() const {

    if (completedGames.empty()) {
        cout << "\nNo completed games available.\n";
        return;
    }

    for (const Game& game : completedGames) {

        cout << "\n====================================\n";
        cout << "GAME VS " << game.opponent << endl;
        cout << "Date: " << game.date << endl;
        cout << "Result: " << game.result << endl;

        cout << "====================================\n";

        int totalPoints = 0;
        int totalRebounds = 0;
        int totalAssists = 0;

        int highestPoints = -1;
        string topScorer = "None";

        cout << "\nPLAYER STATLINES\n";

        for (const PlayerGameStats& stats : game.playerStats) {

            cout << "\n" << stats.playerName;

            if (!stats.played) {
                cout << " - DNP\n";
                continue;
            }

            cout << "\nPoints: " << stats.points;
            cout << " | Rebounds: " << stats.rebounds;
            cout << " | Assists: " << stats.assists << endl;

            totalPoints += stats.points;
            totalRebounds += stats.rebounds;
            totalAssists += stats.assists;

            if (stats.points > highestPoints) {
                highestPoints = stats.points;
                topScorer = stats.playerName;
            }
        }

        cout << "\nTEAM SUMMARY\n";
        cout << "Total Points: " << totalPoints << endl;
        cout << "Total Rebounds: " << totalRebounds << endl;
        cout << "Total Assists: " << totalAssists << endl;

        cout << "Top Scorer: " << topScorer
             << " (" << highestPoints << " points)\n";

        cout << "====================================\n";
    }
}

// Copy of the upcoming games in queue order. O(n)
DynamicArray<Game> GameQueue::getAllGames() const {
    DynamicArray<Game> result;

    for (QueueNode* current = head; current != nullptr; current = current->next) {
        result.pushBack(current->game);
    }

    return result;
}

const DynamicArray<Game>& GameQueue::getCompletedGames() const {
    return completedGames;
}

void GameQueue::addCompletedGame(const Game& game) {
    completedGames.pushBack(game);
}
