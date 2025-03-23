#ifndef ARENA_MANAGER_H
#define ARENA_MANAGER_H

#include <QWidget>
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
#include <QString>
#include <QVariant>
#include <QCoreApplication>
#include <QColor>
#include <QCloseEvent>

class QGraphicsScene;

#include "bloqus_widget.h"

namespace tournament {
namespace model {
    class Player;
}
}

enum class PlayerType {
    External,
    Computer
};

class ArenaManager : public QWidget {
    Q_OBJECT

public:
    explicit ArenaManager(QWidget *parent = nullptr);
    explicit ArenaManager(const QVector<QPair<QString, QString>>& players, QWidget *parent = nullptr);
    
    QMap<QString, int> getScores() const;
    
    bool isMatchDone() const;

signals:
    void matchCompleted();

protected:
    void closeEvent(QCloseEvent *event) override;
    void addPlayerFromProgramPath(const QString &path, const QString &nickname);

private slots:
    void onAddPlayerButtonClicked();
    void onAddAIButtonClicked();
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
    QPushButton *_addAIBtn;
    QPushButton *_startMatchBtn;
    QPushButton *_stopMatchBtn;
    
    QMap<QString, PlayerType> _playerTypes;
    
    bool _tournamentMode;
    
    QMap<QString, int> _scores;
    
    bool _matchDone;
    
    void initializeUI(bool showPlayerSelection);
    
    void setupGameWithPlayers();
    
    void cleanupBloqusWidget(BloqusWidget* widget);
    
    void cleanupExternalPlayerProcesses();
    
    void appendToLog(const QString& message, const QColor& color = Qt::black, bool isError = false);

    static const unsigned int PIECE_FLIP_NONE = 0;
    static const unsigned int PIECE_FLIP_HORIZONTAL = 1;
    static const unsigned int PIECE_FLIP_VERTICAL = 2;
    static const unsigned int PIECE_FLIP_BOTH = 3;
};

#endif // ARENA_MANAGER_H
