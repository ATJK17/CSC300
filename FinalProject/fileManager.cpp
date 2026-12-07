// fileManager.cpp - Text file saving and loading
#include "fileManager.h"

#include <fstream>
#include <iomanip>
#include <iostream>
#include <random>
#include <utility>

#include "dynamicArray.h"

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
    DynamicArray<Player> players = roster.getAllPlayers();

    for (const Player& player : players) {
        playerFile << player.id << " "
                   << quoted(player.name) << " "
                   << quoted(player.position) << " "
                   << player.points << " "
                   << player.rebounds << " "
                   << player.assists << "\n";
    }

    // Save upcoming games
    DynamicArray<Game> games = schedule.getAllGames();

    for (const Game& game : games) {
        gameFile << quoted(game.opponent) << " "
                 << quoted(game.date) << " "
                 << quoted(game.location) << "\n";
    }

    // Save completed games
    const DynamicArray<Game>& completedGames = schedule.getCompletedGames();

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
        DynamicArray<Player> loaded;
        Player player;

        while (playerFile >> player.id
                          >> quoted(player.name)
                          >> quoted(player.position)
                          >> player.points
                          >> player.rebounds
                          >> player.assists) {
            loaded.pushBack(player);
        }

        // The file is saved in sorted ID order. Inserting sorted data would
        // turn the BST into a linked list (O(n) operations), so shuffle first
        // (Fisher-Yates, O(n)).
        mt19937 rng(random_device{}());

        for (int i = loaded.size() - 1; i > 0; i--) {
            uniform_int_distribution<int> pick(0, i);
            swap(loaded[i], loaded[pick(rng)]);
        }

        for (const Player& p : loaded) {
            roster.insert(p);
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

                game.playerStats.pushBack(stats);
            }

            schedule.addCompletedGame(game);
        }
    }

    cout << "\nSaved data loaded successfully.\n";
}
