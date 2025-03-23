#include "Player.h"

#include <iostream>

using namespace std;

Player::Player(const string& name, const string& filePath)
    : _name(name), _filePath(filePath), _hasBeenFirst(false), _globalScore(0) {}

string Player::getName() const { return _name; }

string Player::getFilePath() { return _filePath; }

unsigned int Player::globalScore() const { return _globalScore + sumPendingScores(); }

bool Player::hasBeenFirst() { return _hasBeenFirst; }

void Player::hasBeenFirst(bool hasBeenFirst) { _hasBeenFirst = hasBeenFirst; }

ostream& operator<<(ostream& os, const Player& obj) {
    os << obj.getName() << " " << obj.globalScore() << " (" << obj._globalScore << ") ";
    os << "( ";
    for (auto s : obj._pendingScores) {
        os << s << " ";
    }
    os << ")";
    return os;
}

void Player::pendingScore(unsigned int score) { _pendingScores.push_back(score); }

void Player::processPendingScores() {
    _globalScore += sumPendingScores();
    _pendingScores.clear();
}

unsigned int Player::sumPendingScores() const {
    unsigned int sum = 0;
    for (auto score : _pendingScores) {
        sum += score;
    }
    return sum;
}
