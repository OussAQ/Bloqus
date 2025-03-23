#include "LevelManager.h"

using namespace std;

LevelManager::LevelManager(vector<Player*> players) : _curIndex(0) {
    _levels.push_back(_levelBuilder.buildLevel(_curIndex, players));
}

void LevelManager::nextLevel() {
    if (hasNextLevel()) {
        auto winners = curLevel()->winners();
        _curIndex++;
        Level* level = _levelBuilder.buildLevel(_curIndex, *winners);
        _levels.push_back(level);
    }
}

Level* LevelManager::curLevel() { return _levels[_curIndex]; }

bool LevelManager::hasNextLevel() { return _curIndex + 1 < 4; }

int LevelManager::curLevelIndex() { return _curIndex; }
