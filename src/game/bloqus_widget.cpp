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
        addComputerPlayer(QString(" "), ALLOWED_TIME_5_MINUTES);
    }
    _ui->grid_view->setup(_game);
    this->showMaximized();
}

void BloqusWidget::newGame(unsigned int numberOfPlayers)
{
    if (_game != nullptr) {
        _ui->grid_view->setup(nullptr);
        
        disconnect(_game, &Game::Game::currentPlayerChanged, this, &BloqusWidget::onCurrentPlayerChanged);
        disconnect(_game, &Game::Game::playerMoveRejected, this, &BloqusWidget::onMoveRejected);
        disconnect(_game, &Game::Game::gameEnds, this, &BloqusWidget::onGameEnds);
        
        for (unsigned int i = 0; i < _game->nbPlayers(); i++) {
            Game::Player_Id pid = Game::indexToPlayerId(i);
            if (Game::Player* player = _game->player(pid)) {
                disconnect(player, SIGNAL(timeChanged()), this, SLOT(onPlayerTimeout()));
            }
        }
        
        _game->deleteLater();
        _game = nullptr;
    }

    _playerIndexToAdd = 0;
    _game = new Game::Game(this);
    _game->initialize(20, numberOfPlayers);
    connect(_game, &Game::Game::currentPlayerChanged, this, &BloqusWidget::onCurrentPlayerChanged);
    connect(_game, &Game::Game::playerMoveRejected, this, &BloqusWidget::onMoveRejected);
    connect(_game, &Game::Game::gameEnds, this, &BloqusWidget::onGameEnds);

    for (unsigned int i = 0; i < numberOfPlayers; i++) {
        Game::Player_Id pid = Game::indexToPlayerId(i);
        if (Game::Player* player = _game->player(pid)) {
            connect(player, SIGNAL(timeChanged()), this, SLOT(onPlayerTimeout()));
        }
    }
}

void BloqusWidget::onPlayerTimeout()
{
    Game::Player* player = qobject_cast<Game::Player*>(sender());
    if (player && player->isCurrent() && player->remainingTime() == 0) {
        if (Game::External_Player* extPlayer = dynamic_cast<Game::External_Player*>(player)) {
            extPlayer->suggestMove(Game::Piece_Shape::No_Shape, 0, 0);
            emit playerMoveRejected(QString("Player %1 timed out").arg(player->id()), player->id());
        }
    }
}

Game::Player_Id BloqusWidget::addGenericPlayer(const QString& name, unsigned int allowed_time, bool isExternal)
{
    if (_game->nbPlayers() == _playerIndexToAdd) {
        emit errorMessage(QString("%1 players were already added").arg(_playerIndexToAdd));
        return Game::Player_Id::No_Player;
    }

    Game::Player_Id pid = Game::indexToPlayerId(_playerIndexToAdd);
    if (isExternal) {
        _game->createExternalPlayer(pid, name, allowed_time);
    } else {
        _game->createComputerPlayer(pid, name, allowed_time);
    }
    _playerIndexToAdd++;
    return pid;
}

Game::Player_Id BloqusWidget::addComputerPlayer(const QString& name, unsigned int allowed_time)
{
    return addGenericPlayer(name, allowed_time, false);
}

Game::Player_Id BloqusWidget::addExternalPlayer(const QString& name, unsigned int allowed_time)
{
    return addGenericPlayer(name, allowed_time, true);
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

void BloqusWidget::closeWidget()
{
    stopGame();
    this->close();
}

bool BloqusWidget::checkPlayerAction(Bloqus::Game::Player_Id pid, Bloqus::Game::Piece_Shape pieceShape)
{
    if (not _game->player(pid)->pieceAvailable(pieceShape)) {
        emit playerActionRejected(QString("Piece not available"), pid);
        return false;
    }
    if (not _game->player(pid)->isCurrent()) {
        emit playerActionRejected(QString("Not player's turn"), pid);
        return false;
    }
    if (not _game->player(pid)->isExternal()) {
        emit playerActionRejected(QString("Player cannot be controlled"), pid);
        return false;
    }

    return true;
}

void BloqusWidget::playerRotatePieceClockwise(Game::Player_Id pid, const Game::Piece_Shape pieceShape, unsigned int numberOfRotations)
{
    if (not checkPlayerAction(pid, pieceShape)) {
        return;
    }

    for (unsigned int i = 0; i < numberOfRotations; i++) {
        _game->player(pid)->piece(pieceShape)->rotate(Rotation_Direction::Rotate_Clockwise);
    }
}

void BloqusWidget::playerFlipPiece(Game::Player_Id pid, const Game::Piece_Shape pieceShape, Qt::Orientation orientation)
{
    if (not checkPlayerAction(pid, pieceShape)) {
        return;
    }

    _game->player(pid)->piece(pieceShape)->flip(orientation);
}

void BloqusWidget::playerPlayMove(Game::Player_Id pid, const Game::Piece_Shape pieceShape, unsigned row, unsigned col)
{
    if (not _game->player(pid)->pieceAvailable(pieceShape)) {
        emit playerMoveRejected(QString("Piece not available"), pid);
        return;
    }
    if (not _game->player(pid)->isCurrent()) {
        emit playerMoveRejected(QString("Not player's turn"), pid);
        return;
    }
    if (not _game->player(pid)->isExternal()) {
        emit playerMoveRejected(QString("Player cannot be controlled"), pid);
        return;
    }

    Game::External_Player* externalPlayer = dynamic_cast<Game::External_Player*>(_game->player(pid));
    externalPlayer->suggestMove(pieceShape, row, col);
}

unsigned int BloqusWidget::getPoints(Game::Player_Id pid)
{
    if (!_game) {
        qDebug() << "Error: _game is NULL when getting points!";
        return 0;
    }

    if (pid == Game::Player_Id::No_Player || pid < 0 || pid >= _game->nbPlayers()) {
        qDebug() << "Error: Invalid Player ID:" << pid;
        return 0;
    }

    Game::Player* player = _game->player(pid);
    if (!player) {
        qDebug() << "Error: player() returned NULL for Player ID:" << pid;
        return 0;
    }

    return player->points();
}

int BloqusWidget::getNumberOfPlayers() const {
    if (!_game) {
        qDebug() << "Error: _game is NULL when fetching number of players!";
        return 0;
    }
    return _game->nbPlayers();
}

Bloqus::Game::Player* BloqusWidget::getPlayer(Bloqus::Game::Player_Id pid) const {
    if (!_game) {
        qDebug() << "Error: _game is NULL when fetching player!";
        return nullptr;
    }

    return _game->player(pid);
}

void BloqusWidget::stopGame() {
    if (_game) {
        qDebug() << "Stopping BloqusWidget game...";
        _game->stopGame();
        QCoreApplication::processEvents();
        emit gameEnds();
    }
}

void BloqusWidget::onMoveRejected(const ::Bloqus::Game::Player_Move& pm)
{
    emit playerMoveRejected(QString("Player %1 move rejected").arg(pm.player()), pm.player());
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

void BloqusWidget::closeEvent(QCloseEvent *event)
{
    if (_game) {
        qDebug() << "BloqusWidget is closing, stopping the game...";
        stopGame();
    }
    event->accept();
}
