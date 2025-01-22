#ifndef MAINWIDGET_H
#define MAINWIDGET_H

#include <QMainWindow>

#include "bloqus_widget.h"

class MainWidget : public QMainWindow {
    Q_OBJECT

public:
    MainWidget(QWidget *parent = nullptr);
    void createBloqus();

public slots:
    void onError(QString message);

private:
    Bloqus::Gui::BloqusWidget *_bloqus_widget;
};

#endif // MAINWIDGET_H
