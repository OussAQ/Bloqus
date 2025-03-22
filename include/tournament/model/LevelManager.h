#ifndef LEVELMANAGER_H
#define LEVELMANAGER_H

#include <vector>

#include "LevelBuilder.h"

class LevelManager {
   private:
    std::vector<Level*> _levels;
    LevelBuilder _levelBuilder;
    int _curIndex;

   public:
    LevelManager(std::vector<Player*> _players);

    void nextLevel();
    Level* curLevel();
    int curLevelIndex();
    bool hasNextLevel();
};

#endif  // LEVELMANAGER_H
