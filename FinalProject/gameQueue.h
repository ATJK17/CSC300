
#ifndef GAMEQUEUE_H
#define GAMEQUEUE_H

#include <iostream>
#include <string>
#include <queue>
#include <vector>

#include "players.h"

struct PlayerGameStats {
    int playerId;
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

    std::vector<PlayerGameStats> playerStats;
};

class GameQueue {
private:
    std::queue<Game> games;
    std::vector<Game> completedGames;

public:
    void addGame(Game game);
    void displaySchedule();

    bool processNextGame();
    void processNextGame(PlayerBST& players);

    void displayCompletedGames() const;

    std::vector<Game> getAllGames();
    std::vector<Game> getCompletedGames() const;
    void addCompletedGame(const Game& game);
};

#endif
