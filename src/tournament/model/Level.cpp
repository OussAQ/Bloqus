#include "Level.h"

using namespace std;

#include <algorithm>

Level::Level(const vector<Pool*> pools, int winnersPerRound)
    : _pools(pools), _curIndex(0), _winnersPerRound(winnersPerRound) {
    for (auto pool : _pools) {
        _rounds.push_back(Round(pool));
    }
}

Pool* Level::curPool() { return curRound()->curPool(); }

Match* Level::curMatch() { return curRound()->curMatch(); }

void Level::nextMatch() {
    if (curRound()->hasNextMatch()) {
        curRound()->nextMatch();
    } else if (hasNextRound()) {
        nextRound();
    }
}

Round* Level::curRound() { return &_rounds[_curIndex]; }

bool Level::hasNextRound() { return _curIndex + 1 < (int)_rounds.size(); }

void Level::nextRound() {
    if (hasNextRound()) {
        _curIndex++;
    }
}

void Level::playMatch() { curRound()->playCurMatch(); }

int Level::numberOfMatches() {
    int length = 0;
    for (auto r : _rounds) {
        length += r.size();
    }
    return length;
}

bool Level::isDone() { return (hasNextRound() == false && curRound()->isDone() == true); }

void Level::computeWinners() {
    for (auto round : _rounds) {
        auto roundWinners = round.ranking(_winnersPerRound);
        _winners.insert(_winners.end(), roundWinners->begin(), roundWinners->end());
    }
    sort(_winners.begin(), _winners.end(), [](Player* a, Player* b) { return a->globalScore() > b->globalScore(); });
}

vector<Player*>* Level::winners() {
    if (isDone() && _winners.size() == 0) {
        computeWinners();
    }
    return &_winners;
}

int Level::curMatchIndex() { return curRound()->curMatchIndex(); }

int Level::curRoundIndex() { return _curIndex; }

int Level::curRoundNumber() { return (int)_rounds.size(); }
