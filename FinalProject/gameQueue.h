// gameQueue.h
// FIFO queue (linked list) of upcoming games, plus the list of finished games.
#ifndef GAMEQUEUE_H
#define GAMEQUEUE_H

#include <iostream>
#include <string>

#include "dynamicArray.h"
#include "players.h"
#include "undoStack.h"

struct PlayerGameStats {
    int playerId = 0;
    std::string playerName;

    int points = 0;
    int rebounds = 0;
    int assists = 0;

    bool played = false;
};

struct Game {
    std::string opponent;
    std::string date;
    std::string location;
    std::string result;  // WIN or LOSS

    DynamicArray<PlayerGameStats> playerStats;
};

// addGame (enqueue): O(1)    dequeue: O(1)    view schedule: O(n)
class GameQueue {
private:
    struct QueueNode {
        Game game;
        QueueNode* next;
    };

    QueueNode* head;      // next game to be played
    QueueNode* tail;      // newest scheduled game
    int count;

    DynamicArray<Game> completedGames;

    bool dequeue(Game& out);

public:
    GameQueue();
    ~GameQueue();
    GameQueue(const GameQueue&) = delete;
    GameQueue& operator=(const GameQueue&) = delete;

    void addGame(const Game& game);
    void displaySchedule() const;
    bool isEmpty() const;
    int size() const;

    // Play the next game: asks for each player's stats, adds them to the
    // players' totals, records the game, and logs the changes for undo.
    void processNextGame(PlayerBST& players, UndoStack& undoStack);

    // Undo helper: moves the most recent finished game back to the FRONT of
    // the schedule so it is the next game again.
    bool undoLastCompletedGame();

    void displayCompletedGames() const;

    DynamicArray<Game> getAllGames() const;
    const DynamicArray<Game>& getCompletedGames() const;
    void addCompletedGame(const Game& game);
};

#endif
