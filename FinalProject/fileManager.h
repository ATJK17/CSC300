// fileManager.h
// Saves and loads players, upcoming games, and completed games.
#ifndef FILEMANAGER_H
#define FILEMANAGER_H

#include "players.h"
#include "gameQueue.h"

bool saveData(PlayerBST& roster, GameQueue& schedule);
void loadData(PlayerBST& roster, GameQueue& schedule);

#endif
