#ifndef TOURNAMENT_H
#define TOURNAMENT_H

#include <vector>

#include "Level.h"
#include "LevelManager.h"
#include "Match.h"
#include "Pool.h"

class Tournament {
   private:
    std::vector<Player*> _players;
    LevelManager* _mgr;

    std::string filename(const std::string& filepath);
    void initPlayers(const std::vector<std::string> paths);

   public:
    Tournament(const std::vector<std::string> paths);

    Pool* curPool();
    Match* curMatch();
    void nextMatch();
    void playMatch();
    int numberOfMatches();
    std::vector<Player*>* winners();
    void nextLevel();
    std::vector<Player*>* players();
    int curMatchIndex();
    int curRoundIndex();
    int curRoundNumber();
    int curLevelIndex();
};

#endif  // TOURNAMENT_H
