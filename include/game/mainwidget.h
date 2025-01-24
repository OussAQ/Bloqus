#ifndef MAINWIDGET_H
#define MAINWIDGET_H

#include <QMainWindow>

#include "bloqus_widget.h"

class MainWidget : public QMainWindow {
    Q_OBJECT

public:
    MainWidget(QWidget *parent = nullptr);

public slots:
    void onError(QString message);
    void onStartGameButtonClicked();
    void onStepByStepGameButtonClicked();
    void onCloseBloqusButtonClicked();

private:
    BloqusWidget *_bloqus_widget;
};

#endif // MAINWIDGET_H
