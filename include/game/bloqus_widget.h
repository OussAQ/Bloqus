#ifndef BLOQUS_WIDGET_H
#define BLOQUS_WIDGET_H

#include <QMainWindow>
#include <QDialog>
#include <QCloseEvent>

#include "bloqus_game.h"
#include "bloqus_game_game.h"

namespace Ui {
    class BloqusWidget;
}

class BloqusWidget : public QWidget {
    Q_OBJECT

public:
    static const unsigned int ALLOWED_TIME_5_MINUTES = 300;

    BloqusWidget(QWidget *parent = nullptr);

    void displayWaitingBoard(unsigned int numberOfPlayers);
    void newGame(unsigned int numberOfPlayers);
    Bloqus::Game::Player_Id addComputerPlayer(const QString& name, unsigned int allowed_time);
    Bloqus::Game::Player_Id addExternalPlayer(const QString& name, unsigned int allowed_time);
    void startGame();
    void stopGame();

    void playerRotatePieceClockwise(Bloqus::Game::Player_Id pid, const Bloqus::Game::Piece_Shape pieceShape, unsigned int numberOfRotations);
    void playerFlipPiece(Bloqus::Game::Player_Id pid, const Bloqus::Game::Piece_Shape pieceShape, Qt::Orientation orientation);
    void playerPlayMove(Bloqus::Game::Player_Id pid, const Bloqus::Game::Piece_Shape pieceShape, unsigned row, unsigned col);
    unsigned int getPoints(Bloqus::Game::Player_Id pid);

    int getNumberOfPlayers() const;
    Bloqus::Game::Player* getPlayer(Bloqus::Game::Player_Id pid) const;
    Bloqus::Game::Game* getGame() const { return _game; }

    void closeWidget();

protected:
    void closeEvent(QCloseEvent *event) override;
    void onPlayerTimeout();

public slots:
    void onMoveRejected(const Bloqus::Game::Player_Move& pm);
    void onCurrentPlayerChanged(Bloqus::Game::Player_Id newPID);
    void onGameEnds();

signals:
    void playerActionRejected(const QString& message, Bloqus::Game::Player_Id pid);
    void playerMoveRejected(const QString& message, Bloqus::Game::Player_Id pid);
    void errorMessage(const QString& message);
    void currentPlayerChanged(Bloqus::Game::Player_Id pid);
    void gameEnds();

private:
    Bloqus::Game::Player_Id addGenericPlayer(const QString& name, unsigned int allowed_time, bool isExternal);
    bool checkPlayerAction(Bloqus::Game::Player_Id pid, Bloqus::Game::Piece_Shape pieceShape);

    Ui::BloqusWidget* _ui;
    Bloqus::Game::Game* _game;
    unsigned int _playerIndexToAdd;
    QString _errorMessage;
};

#endif // BLOQUS_WIDGET_H
