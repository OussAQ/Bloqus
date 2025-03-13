#include "LevelBuilder.h"

using namespace std;

LevelBuilder::LevelBuilder() {}

vector<Pool*> LevelBuilder::initPools(vector<Player*> players) {
    vector<Pool*> pools;
    for (size_t i = 0; i < players.size(); i += 4) {
        vector<Player*> temp = {players.at(i), players.at(i + 1), players.at(i + 2), players.at(i + 3)};
        pools.push_back(new Pool(temp));
    }
    return pools;
}

vector<Pool*> LevelBuilder::initPoolsDouble(vector<Player*> players) {
    vector<Pool*> pools;
    for (size_t i = 0; i < players.size(); i += 2) {
        vector<Player*> temp = {players.at(i), players.at(i + 1), players.at(i), players.at(i + 1)};
        pools.push_back(new Pool(temp));
    }
    return pools;
}

Level* LevelBuilder::buildLevel(int levelNumber, std::vector<Player*> players) {
    switch (levelNumber) {
        case 0:
            return buildLevel0(players);
        case 1:
            return buildLevel1(players);
        case 2:
            return buildLevel2(players);
        case 3:
            return buildLevel3(players);
        default:
            return nullptr;
    }
}

Level* LevelBuilder::buildLevel0(std::vector<Player*> players) { return new Level(initPools(players), 2); }

Level* LevelBuilder::buildLevel1(std::vector<Player*> players) { return new Level(initPools(players), 1); }

Level* LevelBuilder::buildLevel2(std::vector<Player*> players) { return new Level(initPoolsDouble(players), 1); }

Level* LevelBuilder::buildLevel3(std::vector<Player*> players) { return new Level(initPoolsDouble(players), 1); }