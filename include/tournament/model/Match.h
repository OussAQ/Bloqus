#ifndef MATCH_H
#define MATCH_H

#include <iostream>
#include <utility>
#include <vector>

#include "Player.h"

class Match {
   private:
    std::vector<std::pair<Player*, unsigned int>> _playersScores;
    bool _isDone;

   public:
    Match(std::vector<Player*> players);
    unsigned int getScore(Player* p);
    void play();
    void syncScores();
    bool isDone();
    friend std::ostream& operator<<(std::ostream& os, const Match& obj);
    int size();
    Player* player(int index);
};

#endif  // MATCH_H
