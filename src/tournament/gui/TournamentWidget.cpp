#include "TournamentWidget.h"

#include <QFrame>
#include <QGridLayout>
#include <QLabel>
#include <QMessageBox>
#include <QShortcut>

using namespace std;

TournamentWidget::TournamentWidget(Tournament* tournament, QWidget* parent) : QWidget(parent), _tournament(tournament) {
    // next match button
    _match = new QPushButton("Next Match");
    connect(_match, &QPushButton::clicked, this, &TournamentWidget::nextMatch);
    QShortcut* leftShortcut = new QShortcut(Qt::Key_Left, this);
    connect(leftShortcut, &QShortcut::activated, _match, &QPushButton::click);
    _match->setEnabled(false);

    // play button
    _play = new QPushButton("Play Match");
    connect(_play, &QPushButton::clicked, this, &TournamentWidget::playCurMatch);
    QShortcut* rightShortcut = new QShortcut(Qt::Key_Right, this);
    connect(rightShortcut, &QShortcut::activated, _play, &QPushButton::click);
    _play->setEnabled(true);

    // current displays
    _curPool = new PoolWidget(_tournament->curPool(), "Current Pool");
    _curMatch = new MatchWidget(_tournament->curMatch(), "Current Match");

    // all the index labels
    _matchNumber = new NumberDisplayWidget("Match ", _tournament->curMatchIndex() + 1, 3, 12);
    _poolNumber =
        new NumberDisplayWidget("Round ", _tournament->curRoundIndex() + 1, _tournament->curRoundNumber(), 12);
    _levelNumber = new NumberDisplayWidget("Level ", _tournament->curLevelIndex() + 1, 4, 20);
    _levelNumber->setAlignment(Qt::AlignCenter);
    _levelNumber->setContentsMargins(10, 10, 10, 10);

    // horizontalBar
    QFrame* horizontalBar = new QFrame();
    horizontalBar->setFrameShape(QFrame::HLine);
    horizontalBar->setFrameShadow(QFrame::Sunken);
    horizontalBar->setLineWidth(1);

    QLabel* left = new QLabel("Shortcut: left arrow ←");
    left->setStyleSheet("color : grey; ");

    QLabel* right = new QLabel("Shortcut: right arrow →");
    right->setStyleSheet("color : grey; ");

    // add to layout
    QGridLayout* layout = new QGridLayout(this);

    layout->addWidget(_levelNumber, 0, 0, 1, 2);
    layout->addWidget(horizontalBar, 1, 0, 1, 2);

    layout->addWidget(_poolNumber, 2, 0);
    layout->addWidget(_curPool, 3, 0);
    layout->addWidget(_match, 4, 0);
    layout->addWidget(left, 5, 0);

    layout->addWidget(_matchNumber, 2, 1);
    layout->addWidget(_curMatch, 3, 1);
    layout->addWidget(_play, 4, 1);
    layout->addWidget(right, 5, 1);

    layout->setRowStretch(0, 0);
    layout->setRowStretch(1, 0);
    layout->setRowStretch(2, 0);
    layout->setRowStretch(3, 0);
    layout->setRowStretch(4, 0);
    layout->setRowStretch(5, 0);
}

bool TournamentWidget::levelDone() {
    return (_tournament->curRoundIndex() + 1 == _tournament->curRoundNumber() && _tournament->curMatchIndex() + 1 == 3);
}

bool TournamentWidget::tournamentDone() { return (levelDone() && _tournament->curLevelIndex() == 3); }

void TournamentWidget::nextMatch() {
    _match->setEnabled(false);
    _play->setEnabled(true);

    if (tournamentDone()) {
        _match->setEnabled(false);
        _play->setEnabled(false);
        messageBox("The tournament is done!");
    } else if (levelDone()) {
        _tournament->nextLevel();
    } else if (!_tournament->curMatch()->isDone()) {
        messageBox("Match must be played!");
    } else {
        _tournament->nextMatch();
    }
    update();
}

void TournamentWidget::playCurMatch() {
    _match->setEnabled(true);
    _play->setEnabled(false);

    if (_tournament->curMatch()->isDone()) {
        messageBox("The match has already been played!");
    } else {
        _tournament->playMatch();
    }
    update();
    emit updateScores();
}

void TournamentWidget::update() {
    _curPool->update(_tournament->curPool());
    _curMatch->update(_tournament->curMatch());

    _matchNumber->update(_tournament->curMatchIndex() + 1, 3);
    _poolNumber->update(_tournament->curRoundIndex() + 1, _tournament->curRoundNumber());
    _levelNumber->update(_tournament->curLevelIndex() + 1, 4);
}

void TournamentWidget::nextLevel() { _tournament->nextLevel(); }

void TournamentWidget::messageBox(QString text) {
    QMessageBox box;
    box.setStandardButtons(QMessageBox::Ok);
    box.setText(text);
    box.setWindowModality(Qt::ApplicationModal);
    box.setWindowFlags(box.windowFlags() | Qt::WindowStaysOnTopHint);
    box.exec();
}
