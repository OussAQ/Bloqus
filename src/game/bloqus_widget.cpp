#include <QtDebug>
#include <QFileDialog>
#include <QGraphicsSimpleTextItem>

#include "bloqus_game_game.h"
#include "bloqus_game_player.h"
#include "ui_bloqus_widget.h"
#include "bloqus_gui.h"
#include "bloqus_gui_game_scene.h"
#include "bloqus_widget.h"
#include "bloqus_game.h"
#include "bloqus_game_grid.h"
#include "bloqus_game_piece.h"
#include "bloqus_game_external_player.h"

using namespace Bloqus;

BloqusWidget::BloqusWidget(QWidget *parent):
    QWidget(parent),
    _ui(new Ui::BloqusWidget),
    _game(0)
{
    _ui->setupUi(this);
}

void BloqusWidget::displayWaitingBoard(unsigned int numberOfPlayers)
{
    newGame(numberOfPlayers);
    for (int i = 0; i < numberOfPlayers; i++) {
        addPlayer(QString(" "), ALLOWED_TIME_5_MINUTES);
    }
    _ui->grid_view->setup(_game);
    this->showMaximized();
}

void BloqusWidget::newGame(unsigned int numberOfPlayers)
{
    if ( _game != 0 ) {
        _game->deleteLater();
        _game = 0;
    }

    _playerIndexToAdd = 0;
    _game = new Game::Game(this);
    _game->initialize(20, numberOfPlayers);
    connect(_game, &Game::Game::currentPlayerChanged, this, &BloqusWidget::onCurrentPlayerChanged);
    connect(_game, &Game::Game::playerMoveRejected, this, &BloqusWidget::onMoveRejected);
    connect(_game, &Game::Game::gameEnds, this, &BloqusWidget::onGameEnds);
}

Game::Player_Id BloqusWidget::addPlayer(const QString& name, unsigned int allowed_time)
{
    if (_game->nbPlayers() == _playerIndexToAdd) {
        emit errorMessage(QString("%1 players were already added")
                              .arg(_playerIndexToAdd));
        return Game::Player_Id::No_Player;
    }

    Game::Player_Id pid = Game::indexToPlayerId(_playerIndexToAdd);
    _game->createComputerPlayer(pid, name, allowed_time);
    _playerIndexToAdd += 1;
    return pid;
}

Game::Player_Id BloqusWidget::addExternalPlayer(const QString& name, unsigned int allowed_time)
{
    if (_game->nbPlayers() == _playerIndexToAdd) {
        emit errorMessage(QString("%1 players were already added")
                              .arg(_playerIndexToAdd));
        return Game::Player_Id::No_Player;
    }

    Game::Player_Id pid = Game::indexToPlayerId(_playerIndexToAdd);
    _game->createExternalPlayer(pid, name, allowed_time);
    _playerIndexToAdd += 1;
    return pid;
}

void BloqusWidget::startGame()
{
    if (_game == 0) {
        emit errorMessage(QString("Could not start the game. Create a new game first."));
        return;
    } else if (_game->nbPlayers() != _playerIndexToAdd) {
        emit errorMessage(QString("%1 players were expected but %2 were added")
                              .arg(_game->nbPlayers())
                              .arg(_playerIndexToAdd));
        return;
    }

    _ui->grid_view->setup(_game);
    this->showMaximized();
    _game->startGame();
}

void BloqusWidget::closeWin()
{
    _game->stopGame();
    this->close();
}

void BloqusWidget::playerRotatePieceClockwise(Game::Player_Id pid, const Game::Piece_Shape pieceShape, unsigned int numberOfRotations)
{
    if (not _game->player(pid)->pieceAvailable(pieceShape)) {
        emit playerActionRejected(QString("Piece not available"));
        return;
    }
    if (not _game->player(pid)->isCurrent()) {
        emit playerActionRejected(QString("Not player's turn"));
        return;
    }

    for (int i = 0; i < numberOfRotations; i++) {
        _game->player(pid)->piece(pieceShape)->rotate(Rotation_Direction::Rotate_Clockwise);
    }
}

void BloqusWidget::playerFlipPiece(Game::Player_Id pid, const Game::Piece_Shape pieceShape, Qt::Orientation orientation)
{
    if (not _game->player(pid)->pieceAvailable(pieceShape)) {
        emit playerActionRejected(QString("Piece not available"));
        return;
    }
    if (not _game->player(pid)->isCurrent()) {
        emit playerActionRejected(QString("Not player's turn"));
        return;
    }
    if (not _game->player(pid)->isExternal()) {
        emit playerMoveRejected(QString("Player cannot be controlled"));
        return;
    }

    _game->player(pid)->piece(pieceShape)->flip(orientation);
}

void BloqusWidget::playerPlayMove(Game::Player_Id pid, const Game::Piece_Shape pieceShape, unsigned row, unsigned col)
{
    if (not _game->player(pid)->pieceAvailable(pieceShape)) {
        emit playerMoveRejected(QString("Piece not available"));
        return;
    }
    if (not _game->player(pid)->isCurrent()) {
        emit playerMoveRejected(QString("Not player's turn"));
        return;
    }
    if (not _game->player(pid)->isExternal()) {
        emit playerMoveRejected(QString("Player cannot be controlled"));
        return;
    }

    Game::External_Player *externalPlayer = dynamic_cast<Game::External_Player*>(_game->player(pid));
    externalPlayer->suggestMove(pieceShape, row, col);
}

unsigned int BloqusWidget::getPoints(Game::Player_Id pid)
{
    return _game->player(pid)->points();
}

/********************************** Slots *************************************/

void BloqusWidget::onMoveRejected(const ::Bloqus::Game::Player_Move& pm)
{
    emit playerMoveRejected(QString("Player %1 move rejected").arg(pm.player()));
}

void BloqusWidget::onCurrentPlayerChanged(Game::Player_Id newPID)
{
    if (newPID == 0) {
        return;
    }

    qDebug() << "bloquswidget: Player changed " << newPID;
    emit currentPlayerChanged(newPID);
}

void BloqusWidget::onGameEnds()
{
    emit gameEnds();
}

