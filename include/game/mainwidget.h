#ifndef MAINWIDGET_H
#define MAINWIDGET_H

#include <QMainWindow>

#include "bloqus_widget.h"

class MainWidget : public QMainWindow {
    Q_OBJECT

public:
    MainWidget(QWidget *parent = nullptr);

public slots:
    void onPlayerChanged(Bloqus::Game::Player_Id newPID);
    void onError(QString message);
    void onStartGameButtonClicked();
    void onStepByStepGameButtonClicked();
    void onCloseBloqusButtonClicked();

private:
    BloqusWidget *_bloqus_widget;

    int _test_round = 0;
    bool _step_by_step_game = false;
    Bloqus::Game::Player_Id _alain;
    Bloqus::Game::Player_Id _karim;
    Bloqus::Game::Player_Id _regis;
    Bloqus::Game::Player_Id _clara;
};

#endif // MAINWIDGET_H
