#ifndef MAINWIDGET_H
#define MAINWIDGET_H

#include <QPushButton>
#include <QTabWidget>
#include <QVBoxLayout>
#include <QWidget>

#include "LoadWidget.h"

class MainWidget : public QWidget {
    Q_OBJECT

   public:
    MainWidget(QWidget* parent = nullptr);

   public slots:
    void switchWidget();

   private:
    LoadWidget* _loadWidget;
};

#endif
