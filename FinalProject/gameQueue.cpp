#include "gameQueue.h"
#include <iostream>

using namespace std;

void GameQueue::addGame(Game game) {
    games.push(game);
    cout << "\nGame added successfully!\n";
}

void GameQueue::displaySchedule() {
    if (games.empty()) {
        cout << "\nNo upcoming games scheduled.\n";
        return;
    }

    cout << "\n========== GAME SCHEDULE ==========\n";

    queue<Game> temp = games;
    int number = 1;

    while (!temp.empty()) {
        Game current = temp.front();

        cout << "\nGame #" << number;
        cout << "\nOpponent: " << current.opponent;
        cout << "\nDate: " << current.date;
        cout << "\nLocation: " << current.location;
        cout << "\n-------------------------\n";

        temp.pop();
        number++;
    }
}

bool GameQueue::processNextGame() {
    if (games.empty()) {
        cout << "\nNo games available to process.\n";
        return false;
    }

    Game nextGame = games.front();

    cout << "\nProcessing next game...";
    cout << "\nOpponent: " << nextGame.opponent;
    cout << "\nDate: " << nextGame.date;
    cout << "\nLocation: " << nextGame.location << "\n";

    games.pop();

    return true;
}

void GameQueue::processNextGame(PlayerBST& players) {

    if (games.empty()) {
        cout << "No upcoming games to process.\n";
        return;
    }

    Game currentGame = games.front();

    cout << "\nProcessing game against "
         << currentGame.opponent << "\n";

    vector<Player> roster = players.getAllPlayers();

    if (roster.empty()) {
        cout << "Cannot process game. No players registered.\n";
        return;
    }

    for (const Player& player : roster) {

        PlayerGameStats stats;

        stats.playerId = player.id;
        stats.playerName = player.name;

        char played;

        cout << "\nDid " << player.name << " play? (y/n): ";
        cin >> played;

        if (played == 'y' || played == 'Y') {

            stats.played = true;

            cout << "Points: ";
            cin >> stats.points;

            cout << "Rebounds: ";
            cin >> stats.rebounds;

            cout << "Assists: ";
            cin >> stats.assists;
        }

        else {
            stats.played = false;

            stats.points = 0;
            stats.rebounds = 0;
            stats.assists = 0;

            cout << player.name << " recorded as DNP.\n";
        }

        currentGame.playerStats.push_back(stats);
    }

    char won;

    do {
        cout << "\nDid your team win? (y/n): ";
        cin >> won;

        if (won != 'y' && won != 'Y' &&
            won != 'n' && won != 'N') {
            cout << "Invalid input. Please enter y or n.\n";
        }

    } while (won != 'y' && won != 'Y' &&
            won != 'n' && won != 'N');

    if (won == 'y' || won == 'Y') {
        currentGame.result = "WIN";
    } else {
        currentGame.result = "LOSS";
    }

    completedGames.push_back(currentGame);

    games.pop();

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

vector<Game> GameQueue::getAllGames() {
    vector<Game> result;
    queue<Game> temp = games;

    while (!temp.empty()) {
        result.push_back(temp.front());
        temp.pop();
    }

    return result;
}


vector<Game> GameQueue::getCompletedGames() const {
    return completedGames;
}

void GameQueue::addCompletedGame(const Game& game) {
    completedGames.push_back(game);
}

