#include "Match.h"

#include <cstdlib>
#include <ctime>
#include <iostream>

using namespace std;

Match::Match(vector<Player*> players) : _isDone(false) {
    srand(std::time(nullptr));
    for (const auto& player : players) {
        _playersScores.push_back({player, 0});
    }
    _playersScores[0].first->hasBeenFirst(true);
}

bool Match::isDone() { return _isDone; }

void Match::play() {
    if (_isDone) {
        return;
    }
    for (auto& playerScore : _playersScores) {
        playerScore.second = std::rand() % 100;
    }
    syncScores();
    _isDone = true;
}

void Match::syncScores() {
    for (auto pair : _playersScores) {
        pair.first->pendingScore(pair.second);
    }
}

unsigned int Match::getScore(Player* p) {
    for (auto pair : _playersScores) {
        if (pair.first == p) {
            return pair.second;
        }
    }
    return -1;
}

ostream& operator<<(ostream& os, const Match& obj) {
    for (auto& pair : obj._playersScores) {
        os << pair.first->getName() << " " << pair.second << "\n";
    }
    return os;
}

int Match::size() { return _playersScores.size(); }

Player* Match::player(int index) { return _playersScores.at(index).first; }