#ifndef LEVEL_H
#define LEVEL_H

#include <vector>

#include "Match.h"
#include "Round.h"

class Level {
   private:
    std::vector<Pool*> _pools;
    std::vector<Round> _rounds;
    std::vector<Player*> _winners;

    int _curIndex;
    int _winnersPerRound;

    bool hasNextRound();
    Round* curRound();
    void nextRound();

    void computeWinners();

   public:
    Level(std::vector<Pool*> pools, int winnersPerRound);

    Pool* curPool();
    Match* curMatch();
    void nextMatch();
    std::vector<Player*>* winners();
    void playMatch();
    int numberOfMatches();
    bool isDone();
    int curMatchIndex();
    int curRoundIndex();
    int curRoundNumber();
};

#endif  // LEVEL_H
