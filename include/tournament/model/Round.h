#ifndef ROUND_H
#define ROUND_H

#include <vector>

#include "Match.h"
#include "Pool.h"

class Round {
   private:
    Pool* _pool;
    int _curIndex;

    std::vector<Match> _matches;
    std::vector<Player*> _ranking;

    void processPendingScores();
    void computeRanking();

   public:
    Round(Pool* pool);

    bool hasNextMatch();
    void nextMatch();
    Match* curMatch();
    Pool* curPool();
    void playCurMatch();
    int size();
    bool isDone();
    std::vector<Player*>* ranking(int numberOfWinners);
    int curMatchIndex();
};

#endif  // ROUND_H
