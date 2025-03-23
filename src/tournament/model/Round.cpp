#include "Round.h"

#include <algorithm>
#include <iostream>

using namespace std;

Round::Round(Pool* p) : _pool(p), _curIndex(0) {
    _matches.push_back(Match({p->player(0), p->player(1), p->player(2), p->player(3)}));
    _matches.push_back(Match({p->player(0), p->player(1), p->player(3), p->player(2)}));
    _matches.push_back(Match({p->player(0), p->player(2), p->player(3), p->player(1)}));
}

bool Round::hasNextMatch() { return _curIndex + 1 < 3; }

void Round::nextMatch() {
    if (hasNextMatch()) {
        _curIndex++;
    }
}

Match* Round::curMatch() { return &_matches.at(_curIndex); }

Pool* Round::curPool() { return _pool; }

void Round::playCurMatch() { curMatch()->play(); }

int Round::size() { return _matches.size(); }

void Round::processPendingScores() {
    for (auto p : _pool->players()) {
        p->processPendingScores();
    }
}

void Round::computeRanking() {
    _ranking = _pool->players();
    sort(_ranking.begin(), _ranking.end(),
         [](Player* a, Player* b) { return a->sumPendingScores() > b->sumPendingScores(); });
    processPendingScores();
}

vector<Player*>* Round::ranking(int numberOfWinners) {
    if (isDone() && _ranking.size() == 0) {
        computeRanking();
    }
    return new vector<Player*>(_ranking.begin(), _ranking.begin() + numberOfWinners);
}

bool Round::isDone() { return (hasNextMatch() == false) && (curMatch()->isDone() == true); }

int Round::curMatchIndex() { return _curIndex; }
