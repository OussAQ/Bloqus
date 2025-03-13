#ifndef TAB_WIDGET_H
#define TAB_WIDGET_H

#include <QWidget>

#include "ScoreboardWidget.h"
#include "Tournament.h"
#include "TournamentWidget.h"

class TabWidget : public QWidget {
    Q_OBJECT

   public:
    TabWidget(std::vector<std::string> paths, QWidget* parent = nullptr);

   private:
    Tournament* _tournament;
    ScoreboardWidget* _scoreboardWidget;
    TournamentWidget* _tournamentWidget;
};

#endif
