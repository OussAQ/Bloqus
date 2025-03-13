#include "Tournament.h"

#include <iostream>
#include <string>

using namespace std;

Tournament::Tournament(const vector<string> paths) {
    initPlayers(paths);
    _mgr = new LevelManager(_players);
}

void Tournament::initPlayers(const vector<string> paths) {
    for (auto path : paths) {
        _players.push_back(new Player(filename(path), path));
    }
}

string Tournament::filename(const string& filepath) {
    size_t pos = filepath.find_last_of("/\\");
    if (pos != string::npos) {
        return filepath.substr(pos + 1);
    }
    return filepath;
}

std::vector<Player*>* Tournament::winners() { return _mgr->curLevel()->winners(); }

Match* Tournament::curMatch() { return _mgr->curLevel()->curMatch(); }

Pool* Tournament::curPool() { return _mgr->curLevel()->curPool(); }

void Tournament::nextMatch() { _mgr->curLevel()->nextMatch(); }

void Tournament::playMatch() { _mgr->curLevel()->playMatch(); }

int Tournament::numberOfMatches() { return _mgr->curLevel()->numberOfMatches(); }

void Tournament::nextLevel() { _mgr->nextLevel(); }

std::vector<Player*>* Tournament::players() { return &_players; }

int Tournament::curMatchIndex() { return _mgr->curLevel()->curMatchIndex(); }

int Tournament::curRoundIndex() { return _mgr->curLevel()->curRoundIndex(); }

int Tournament::curRoundNumber() { return _mgr->curLevel()->curRoundNumber(); }

int Tournament::curLevelIndex() { return _mgr->curLevelIndex(); }