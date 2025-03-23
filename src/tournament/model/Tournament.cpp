#include "Tournament.h"

#include <iostream>
#include <string>
#include <QFileInfo>

using namespace std;

Tournament::Tournament(const vector<string> paths) {
    initPlayers(paths);
    _mgr = new LevelManager(_players);
}

void Tournament::initPlayers(const vector<string> paths) {
    for (auto path : paths) {
        // Use QFileInfo to properly handle file paths on different platforms
        QFileInfo fileInfo(QString::fromStdString(path));
        // Use filename as player name, but keep full path for execution
        _players.push_back(new Player(fileInfo.fileName().toStdString(), path));

        // _players.push_back(new Player(filename(path), path));
    }
}

string Tournament::filename(const string& filepath) {
    // This method is now a wrapper around QFileInfo for backward compatibility
    return QFileInfo(QString::fromStdString(filepath)).fileName().toStdString();

/*
    size_t pos = filepath.find_last_of("/\\");
    if (pos != string::npos) {
        return filepath.substr(pos + 1);
    }
    return filepath;
*/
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