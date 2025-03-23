#include "Match.h"

#include <cstdlib>
#include <ctime>
#include <iostream>
#include <QTimer>
#include <QEventLoop>
#include <QApplication>
#include <QMessageBox>

#include "arena_manager.h"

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

    QVector<QPair<QString, QString>> arenaPlayers;
    for (auto& playerScore : _playersScores) {
        QString playerName = QString::fromStdString(playerScore.first->getName());
        QString playerPath = QString::fromStdString(playerScore.first->getFilePath());
        arenaPlayers.append(qMakePair(playerName, playerPath));
    }

    if (arenaPlayers.isEmpty()) {
        cerr << "Error: No players available for the match" << endl;
        _isDone = true;
        return;
    }

    try {
        ArenaManager* arenaManager = new ArenaManager(arenaPlayers);
        arenaManager->resize(800, 600);
        arenaManager->show();

        QEventLoop loop;
        QObject::connect(arenaManager, &ArenaManager::matchCompleted, &loop, &QEventLoop::quit);
        
        QTimer timer;
        timer.setSingleShot(true);
        QObject::connect(&timer, &QTimer::timeout, &loop, &QEventLoop::quit);
        timer.start(300000); 
        
        loop.exec();

        QMap<QString, int> scores = arenaManager->getScores();

        for (auto& playerScore : _playersScores) {
            QString playerName = QString::fromStdString(playerScore.first->getName());
            if (scores.contains(playerName)) {
                playerScore.second = scores[playerName];
            }
        }

        arenaManager->hide();
        arenaManager->deleteLater();
    }
    catch (const exception& e) {
        cerr << "Error during match: " << e.what() << endl;
        QMessageBox::critical(nullptr, "Match Error", 
                             QString("An error occurred during the match: %1").arg(e.what()));
    }
/*
    for (auto& playerScore : _playersScores) {
        playerScore.second = std::rand() % 100;
    }
*/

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