#ifndef MATCH_WIDGET_H
#define MATCH_WIDGET_H

#include <QString>
#include <QTableWidget>
#include <QWidget>

#include "Match.h"

class MatchWidget : public QWidget {
    Q_OBJECT

   public:
    MatchWidget(Match* m, QString name, QWidget* parent = nullptr);
    void update(Match* m);

   private:
    Match* _m;
    QTableWidget* _table;

    void updateView();
};

#endif
