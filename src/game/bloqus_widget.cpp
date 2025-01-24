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

namespace Bloqus {
    namespace Gui {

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

            Game::Player_Suggest_Move_Event* psm = new Game::Player_Suggest_Move_Event(pid, pieceShape, row, col);
            QCoreApplication::postEvent(_game, psm);
        }

        /********************************** Slots *************************************/

        void BloqusWidget::onCurrentPlayerChanged(Game::Player_Id newPID)
        {
            emit currentPlayerChanged(newPID);
        }

        void BloqusWidget::onGameEnds()
        {
            emit gameEnds();
        }

    } // namespace Gui
} // namespace Bloqus
