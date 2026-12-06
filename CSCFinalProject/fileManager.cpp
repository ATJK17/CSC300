
#include "fileManager.h"
#include <fstream>
#include <iomanip>
#include <iostream>
#include <vector>

using namespace std;

bool saveData(PlayerBST& roster, GameQueue& schedule) {

    ofstream playerFile("players.txt");
    ofstream gameFile("games.txt");
    ofstream completedFile("completedGames.txt");

    if (!playerFile || !gameFile || !completedFile) {
        cout << "\nError opening files for saving.\n";
        return false;
    }

    // Save players
    vector<Player> players = roster.getAllPlayers();

    for (const Player& player : players) {
        playerFile << player.id << " "
                   << quoted(player.name) << " "
                   << quoted(player.position) << " "
                   << player.points << " "
                   << player.rebounds << " "
                   << player.assists << "\n";
    }

    // Save upcoming games
    vector<Game> games = schedule.getAllGames();

    for (const Game& game : games) {
        gameFile << quoted(game.opponent) << " "
                 << quoted(game.date) << " "
                 << quoted(game.location) << "\n";
    }

    // Save completed games
    vector<Game> completedGames = schedule.getCompletedGames();

    for (const Game& game : completedGames) {

        completedFile << quoted(game.opponent) << " "
                      << quoted(game.date) << " "
                      << quoted(game.location) << " "
                      << quoted(game.result) << " "
                      << game.playerStats.size() << "\n";

        for (const PlayerGameStats& stats : game.playerStats) {

            completedFile << stats.playerId << " "
                          << quoted(stats.playerName) << " "
                          << stats.points << " "
                          << stats.rebounds << " "
                          << stats.assists << " "
                          << stats.played << "\n";
        }
    }

    cout << "\nData saved successfully!\n";
    return true;
}

void loadData(PlayerBST& roster, GameQueue& schedule) {

    ifstream playerFile("players.txt");
    ifstream gameFile("games.txt");
    ifstream completedFile("completedGames.txt");

    // Load players
    if (playerFile) {
        Player player;

        while (playerFile >> player.id
                          >> quoted(player.name)
                          >> quoted(player.position)
                          >> player.points
                          >> player.rebounds
                          >> player.assists) {
            roster.insert(player);
        }
    }

    // Load upcoming games
    if (gameFile) {
        Game game;

        while (gameFile >> quoted(game.opponent)
                        >> quoted(game.date)
                        >> quoted(game.location)) {
            schedule.addGame(game);
        }
    }

    // Load completed games
    if (completedFile) {

        Game game;
        size_t numberOfPlayers;

        while (completedFile >> quoted(game.opponent)
                             >> quoted(game.date)
                             >> quoted(game.location)
                             >> quoted(game.result)
                             >> numberOfPlayers) {

            game.playerStats.clear();

            for (size_t i = 0; i < numberOfPlayers; i++) {

                PlayerGameStats stats;

                if (!(completedFile >> stats.playerId
                                     >> quoted(stats.playerName)
                                     >> stats.points
                                     >> stats.rebounds
                                     >> stats.assists
                                     >> stats.played)) {
                    cout << "\nError reading completed game data.\n";
                    return;
                }

                game.playerStats.push_back(stats);
            }

            schedule.addCompletedGame(game);
        }
    }

    cout << "\nSaved data loaded successfully.\n";
}
