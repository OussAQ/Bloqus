#include "TabWidget.h"

using namespace std;

#include <QGridLayout>
#include <QLabel>
#include <QTabWidget>

TabWidget::TabWidget(std::vector<std::string> paths, QWidget* parent)
    : QWidget(parent), _tournament(new Tournament(paths)) {
    QTabWidget* tabs = new QTabWidget();

    _tournamentWidget = new TournamentWidget(_tournament);
    _scoreboardWidget = new ScoreboardWidget(_tournament);

    tabs->addTab(_tournamentWidget, "Tournament");
    tabs->addTab(_scoreboardWidget, "Scoreboard");
    connect(_tournamentWidget, &TournamentWidget::updateScores, _scoreboardWidget, &ScoreboardWidget::update);

    QVBoxLayout* layout = new QVBoxLayout(this);
    layout->addWidget(tabs);
}
