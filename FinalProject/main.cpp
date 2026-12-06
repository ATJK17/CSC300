#include <iostream>
#include <string>
#include <limits>

#include "players.h"
#include "maxHeap.h"
#include "gameQueue.h"
#include "undoStack.h"
#include "fileManager.h"

using namespace std;

// Read an integer safely
int readInt(string prompt) {
    int value;

    while (true) {
        cout << prompt;

        if (cin >> value) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }

        cout << "\nPlease enter a valid number.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

// Read a complete line of text
string readText(string prompt) {
    string value;

    cout << prompt;
    getline(cin, value);

    return value;
}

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

        choice = readInt("\nEnter your choice: ");

        switch (choice) {
            case 1: {
                Player newPlayer;

                newPlayer.id = readInt("\nEnter Player ID/Jersey Number: ");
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
                int id = readInt("\nEnter Player ID to search: ");
                roster.searchPlayer(id);
                break;
            }
            
            case 4: {
                int id = readInt("\nEnter Player ID to delete: ");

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

            default:
                cout << "\nInvalid choice. Try again.\n";
        }

    } while (choice != 5);
}

// Game scheduling menu
void gameMenu(GameQueue& schedule, PlayerBST& roster) {
    int choice;

    do {
        cout << "\n========== GAME SCHEDULE ==========\n";
        cout << "1. Add Game\n";
        cout << "2. View Schedule\n";
        cout << "3. Process Next Game\n";
        cout << "4. View Completed Games\n";
        cout << "5. Return to Main Menu\n";

        choice = readInt("\nEnter your choice: ");

        switch (choice) {
            case 1: {
                Game game;

                game.opponent = readText("\nEnter Opponent: ");
                game.date = readText("Enter Game Date (Month Date, Year): ");
                game.location = readText("Enter Location (Home/Away): ");

                schedule.addGame(game);
                break;
            }

            case 2:
                schedule.displaySchedule();
                break;

            case 3:
                schedule.processNextGame(roster);
                break;

            case 4:
                schedule.displayCompletedGames();
                break;

            case 5:
                cout << "\nReturning to main menu\n";
                break;

            default:
                cout << "\nInvalid choice. Try again.\n";
        }

    } while (choice != 5);
}

// Update a player's statistics and record the change
void updatePlayerStats(PlayerBST& roster, UndoStack& undoStack) {
    int id = readInt("\nEnter Player ID/Jersey Number: ");

    Player currentPlayer;

    if (!roster.getPlayer(id, currentPlayer)) {
        cout << "\nPlayer not found.\n";
        return;
    }

    cout << "\nUpdating statistics for " << currentPlayer.name << "\n";

    int points = readInt("Enter new points: ");
    int rebounds = readInt("Enter new rebounds: ");
    int assists = readInt("Enter new assists: ");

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

// Undo the most recent statistics update
void undoLastChange(PlayerBST& roster, UndoStack& undoStack) {
    StatChange change;

    if (!undoStack.undoChange(change)) {
        cout << "\nThere are no changes to undo.\n";
        return;
    }

    Player previous;

    previous.points = change.oldPoints;
    previous.rebounds = change.oldRebounds;
    previous.assists = change.oldAssists;

    if (roster.restoreStats(change.playerId, previous)) {
        cout << "\nLast statistics update successfully undone!\n";
    }
    else {
        cout << "\nCould not find the player to restore.\n";
    }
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
        cout << "\n7. Exit";


        choice = readInt("\n\nEnter your choice: ");

        switch (choice) {
            case 1:
                playerMenu(roster);
                break;

            case 2:
                updatePlayerStats(roster, undoStack);
                break;

            case 3: {
                vector<Player> players = roster.getAllPlayers();

                MaxHeap rankings;

                for (const Player& player : players) {
                    rankings.insert(player);
                }

                rankings.displayRankings();
                break;
            }

            case 4:
                gameMenu(schedule, roster);
                break;

            case 5:
                undoLastChange(roster, undoStack);
                break;

            case 6:
                saveData(roster, schedule);
                break;

            case 7:
                saveData(roster, schedule);
                cout << "\nThank you for using HoopsManager!\n";
                break;

            default:
                cout << "\nInvalid choice. Please try again.\n";
        }

    } while (choice != 7);

    return 0;
}
