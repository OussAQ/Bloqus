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
    void addPlayerFromProgramPath(const QString &path, const QString &nickname);

private slots:
    void onAddPlayerButtonClicked();
    void onStartMatchButtonClicked();
    void onStopMatchButtonClicked();
    void onGameEnded();
    void sendInitialGameDataToPlayer(Bloqus::Game::Player_Id playerId);
    void sendDataToPlayer(Bloqus::Game::Player_Id playerId, const QString &data);
    void onExternalPlayerMoveRequested(Bloqus::Game::Player_Id playerId);
    void onExternalPlayerMoveReceived();
    void onExternalPlayerDebugMessageReceived();
    void onPlayerActionRejected(const QString &message, Bloqus::Game::Player_Id playerId);
    void onPlayerMoveRejected(const QString &message, Bloqus::Game::Player_Id playerId);

protected:
    QString playerNoLastMove() const;

private:
    QTextEdit *_logOutput;
    BloqusWidget* _bloqusWidget;
    QListWidget* _playerList;
    QMap<QString, QString> _playerExecutables;
    QMap<Bloqus::Game::Player_Id, QString> _playerLastMove;
    QMap<Bloqus::Game::Player_Id, QProcess*> _externalPlayerProcesses;
    QMap<Bloqus::Game::Player_Id, bool> _playerNeedsInitialData;
    QHBoxLayout *_mainLayout;
    QPushButton *_addPlayerBtn;

    static const unsigned int PIECE_FLIP_NONE = 0;
    static const unsigned int PIECE_FLIP_HORIZONTAL = 1;
    static const unsigned int PIECE_FLIP_VERTICAL = 2;
    static const unsigned int PIECE_FLIP_BOTH = 3;
};

#endif // ARENA_MANAGER_H
