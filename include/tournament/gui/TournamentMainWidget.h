#ifndef TOURNAMENT_MAIN_WIDGET_H
#define TOURNAMENT_MAIN_WIDGET_H

#include <QPushButton>
#include <QTabWidget>
#include <QVBoxLayout>
#include <QWidget>

#include "LoadWidget.h"

class TournamentMainWidget : public QWidget {
    Q_OBJECT

   public:
    explicit TournamentMainWidget(QWidget* parent = nullptr);

   public slots:
    void switchWidget();

   private:
    LoadWidget* _loadWidget;
};

#endif
