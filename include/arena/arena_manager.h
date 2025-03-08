#ifndef ARENA_MANAGER_H
#define ARENA_MANAGER_H

#include <QMainWindow>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPushButton>
#include <QListWidget>
#include <QTextEdit>
#include <QLabel>
#include <QMap>
#include <QProcess> 
#include <QTimer>
#include <QElapsedTimer>

#include "bloqus_widget.h"

class ArenaManager : public QMainWindow {
    Q_OBJECT

public:
    explicit ArenaManager(QWidget *parent = nullptr);

private slots:
    void onAddPlayerButtonClicked();
    void onStartMatchButtonClicked();
    void onStopMatchButtonClicked();
    void onGameEnded();
    void onExternalPlayerMoveRequested(Bloqus::Game::Player_Id playerId);
    void onExternalPlayerMoveReceived();

private:
    QTimer *_timer;
    QElapsedTimer *_chronometer;

    BloqusWidget* _bloqus_widget;
    QListWidget* playerList;
    QMap<QString, QString> playerExecutables;
    QMap<Bloqus::Game::Player_Id, QProcess*> externalPlayerProcesses;   
    QHBoxLayout *mainLayout;  
    QPushButton *addPlayerBtn;  
};

#endif // ARENA_MANAGER_H
