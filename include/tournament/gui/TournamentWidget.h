#ifndef TOURNAMENTWIDGET_H
#define TOURNAMENTWIDGET_H

#include <QPushButton>
#include <QString>
#include <QWidget>

#include "MatchWidget.h"
#include "NumberDisplayWidget.h"
#include "PoolWidget.h"
#include "Tournament.h"

class TournamentWidget : public QWidget {
    Q_OBJECT

   public:
    TournamentWidget(Tournament* tournament, QWidget* parent = nullptr);

   public slots:
    void nextMatch();
    void playCurMatch();

   signals:
    int updateScores();

   private:
    Tournament* _tournament;
    PoolWidget* _curPool;
    MatchWidget* _curMatch;

    NumberDisplayWidget* _matchNumber;
    NumberDisplayWidget* _poolNumber;
    NumberDisplayWidget* _levelNumber;

    QPushButton* _play;
    QPushButton* _match;

    void update();
    bool levelDone();
    bool tournamentDone();
    void nextLevel();
    void messageBox(QString text);
};

#endif
