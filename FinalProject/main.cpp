// main.cpp - HoopsManager menus

// Data structures (all implemented by us, no std containers):
//   PlayerBST   (players.*)    roster keyed by player ID
//   MaxHeap     (maxHeap.*)    player rankings
//   GameQueue   (gameQueue.*)  upcoming games, first in first out
//   UndoStack   (undoStack.*)  recent stat changes, last in first out
#include <iostream>
#include <string>

#include "players.h"
#include "maxHeap.h"
#include "gameQueue.h"
#include "undoStack.h"
#include "fileManager.h"
#include "input.h"

using namespace std;

const int MAX_ID = 99999;
const int MAX_TOTAL = 100000;

// Player management menu
void playerMenu(PlayerBST& roster) {
    int choice;

    do {
        cout << "\n========== PLAYER MANAGEMENT ==========\n";
        cout << "1. Add Player\n";
        cout << "2. View All Players\n";
        cout << "3. Search for Player\n";
        cout << "4. Delete Player\n";
        cout << "5. Return to Main Menu\n";

        choice = readInt("\nEnter your choice: ", 1, 5);

        switch (choice) {
            case 1: {
                Player newPlayer;

                newPlayer.id = readInt("\nEnter Player ID/Jersey Number: ", 1, MAX_ID);
                newPlayer.name = readText("Enter Player Name: ");
                newPlayer.position = readText("Enter Player Position (PG/SG/SF/PF/C): ");

                if (roster.insert(newPlayer)) {
                    cout << "\nPlayer added successfully!\n";
                }
                else {
                    cout << "\nThat Player ID already exists.\n";
                }

                break;
            }

            case 2:
                roster.displayPlayers();
                break;

            case 3: {
                int id = readInt("\nEnter Player ID to search: ", 1, MAX_ID);
                roster.searchPlayer(id);
                break;
            }

            case 4: {
                int id = readInt("\nEnter Player ID to delete: ", 1, MAX_ID);

                if (roster.deletePlayer(id)) {
                    cout << "\nPlayer deleted successfully!\n";
                }
                else {
                    cout << "\nPlayer not found.\n";
                }

                break;
            }

            case 5:
                cout << "\nReturning to main menu\n";
                break;
        }

    } while (choice != 5);
}

// Game scheduling menu
void gameMenu(GameQueue& schedule, PlayerBST& roster, UndoStack& undoStack) {
    int choice;

    do {
        cout << "\n========== GAME SCHEDULE ==========\n";
        cout << "1. Add Game\n";
        cout << "2. View Schedule\n";
        cout << "3. Process Next Game\n";
        cout << "4. View Completed Games\n";
        cout << "5. Return to Main Menu\n";

        choice = readInt("\nEnter your choice: ", 1, 5);

        switch (choice) {
            case 1: {
                Game game;

                game.opponent = readText("\nEnter Opponent: ");
                game.date = readText("Enter Game Date (Month Date, Year): ");
                game.location = readText("Enter Location (Home/Away): ");

                schedule.addGame(game);
                cout << "\nGame added successfully!\n";
                break;
            }

            case 2:
                schedule.displaySchedule();
                break;

            case 3:
                schedule.processNextGame(roster, undoStack);
                break;

            case 4:
                schedule.displayCompletedGames();
                break;

            case 5:
                cout << "\nReturning to main menu\n";
                break;
        }

    } while (choice != 5);
}

// Replace a player's totals and record the change so it can be undone
void updatePlayerStats(PlayerBST& roster, UndoStack& undoStack) {
    int id = readInt("\nEnter Player ID/Jersey Number: ", 1, MAX_ID);

    Player currentPlayer;

    if (!roster.getPlayer(id, currentPlayer)) {
        cout << "\nPlayer not found.\n";
        return;
    }

    cout << "\nUpdating statistics for " << currentPlayer.name << "\n";

    int points = readInt("Enter new points: ", 0, MAX_TOTAL);
    int rebounds = readInt("Enter new rebounds: ", 0, MAX_TOTAL);
    int assists = readInt("Enter new assists: ", 0, MAX_TOTAL);

    Player previous;

    if (roster.updateStats(id, points, rebounds, assists, previous)) {
        StatChange change;

        change.playerId = id;

        change.oldPoints = previous.points;
        change.oldRebounds = previous.rebounds;
        change.oldAssists = previous.assists;

        change.newPoints = points;
        change.newRebounds = rebounds;
        change.newAssists = assists;

        undoStack.pushChange(change);

        cout << "\nPlayer statistics updated successfully!\n";
    }
}

// Put one player's stats back to what they were before a change
bool restoreChange(PlayerBST& roster, const StatChange& change) {
    Player previous;

    previous.points = change.oldPoints;
    previous.rebounds = change.oldRebounds;
    previous.assists = change.oldAssists;

    return roster.restoreStats(change.playerId, previous);
}

// Undo the most recent change. A processed game is undone as a whole:
// every player's totals are restored and the game returns to the schedule.
void undoLastChange(PlayerBST& roster, GameQueue& schedule, UndoStack& undoStack) {
    StatChange change;

    if (!undoStack.undoChange(change)) {
        cout << "\nThere are no changes to undo.\n";
        return;
    }

    bool allRestored = restoreChange(roster, change);

    // Entries from the same game sit together on the stack.
    for (int i = 1; i < change.groupSize; i++) {
        StatChange next;

        if (!undoStack.undoChange(next)) {
            break;
        }

        if (!restoreChange(roster, next)) {
            allRestored = false;
        }
    }

    if (change.fromGame) {
        schedule.undoLastCompletedGame();
        cout << "\nLast game undone: player totals restored and the game "
             << "is back at the front of the schedule.\n";
    }
    else if (allRestored) {
        cout << "\nLast statistics update successfully undone!\n";
    }

    if (!allRestored) {
        cout << "Note: a player from this change no longer exists, so "
             << "that player's stats could not be restored.\n";
    }
}

void showRankings(PlayerBST& roster) {
    cout << "\nRank players by:\n";
    cout << "1. Points\n";
    cout << "2. Rebounds\n";
    cout << "3. Assists\n";

    int choice = readInt("\nEnter your choice: ", 1, 3);

    // The heap is rebuilt from the BST each time because heap keys can't be
    // updated in place. Building it costs O(n log n).
    MaxHeap rankings(static_cast<RankCategory>(choice - 1));

    DynamicArray<Player> players = roster.getAllPlayers();

    for (const Player& player : players) {
        rankings.insert(player);
    }

    rankings.displayRankings();
}

int main() {
    PlayerBST roster;
    GameQueue schedule;
    UndoStack undoStack;

    // Load previously saved information
    loadData(roster, schedule);

    int choice;

    do {
        cout << "\n====================================\n";
        cout << "          HOOPSMANAGER              \n";
        cout << "  Basketball Team Management System \n";
        cout << "====================================\n";

        cout << "\n1. Manage Players";
        cout << "\n2. Update Player Statistics";
        cout << "\n3. Player Rankings";
        cout << "\n4. Manage Game Schedule";
        cout << "\n5. Undo Last Change";
        cout << "\n6. Save Data";
        cout << "\n7. BST Performance Demo";
        cout << "\n8. Exit";

        choice = readInt("\n\nEnter your choice: ", 1, 8);

        switch (choice) {
            case 1:
                playerMenu(roster);
                break;

            case 2:
                updatePlayerStats(roster, undoStack);
                break;

            case 3:
                showRankings(roster);
                break;

            case 4:
                gameMenu(schedule, roster, undoStack);
                break;

            case 5:
                undoLastChange(roster, schedule, undoStack);
                break;

            case 6:
                saveData(roster, schedule);
                break;

            case 7:
                runBstBenchmark();
                break;

            case 8:
                saveData(roster, schedule);
                cout << "\nThank you for using HoopsManager!\n";
                break;
        }

    } while (choice != 8);

    return 0;
}
