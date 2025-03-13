#ifndef SCOREBOARDWIDGET_H
#define SCOREBOARDWIDGET_H

#include <QTableWidget>
#include <QWidget>

#include "Tournament.h"

class ScoreboardWidget : public QWidget {
    Q_OBJECT

   public:
    ScoreboardWidget(Tournament* tournament, QWidget* parent = nullptr);

   public slots:
    void update();

   private:
    Tournament* _tournament;
    QTableWidget* _table;
};

#endif
