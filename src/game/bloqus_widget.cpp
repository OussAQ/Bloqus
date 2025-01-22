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

namespace Bloqus {
    namespace Gui {

        BloqusWidget::BloqusWidget(QWidget *parent):
            QWidget(parent),
            _ui(new Ui::BloqusWidget),
            _game(0)
        {
            _ui->setupUi(this);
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

        void BloqusWidget::validateMove(Game::Player_Id pid, const Game::Piece* piece, unsigned row, unsigned col) {
            if (row >= _game->grid().size() || col >= _game->grid().size()) {
                emit errorMessage(QString("Move out of bounds."));
                return;
            }

            if (!_game->grid().isEmpty(row, col)) {
                emit errorMessage(QString("Cell is already occupied."));
                return;
            }

            if (!_game->grid().allowedPlayer(pid, row, col)) {
                emit errorMessage(QString("Move not allowed."));
                return;
            }
        }

        void BloqusWidget::placePiece(Game::Player_Id pid, const Game::Piece* piece, unsigned row, unsigned col) {
            if (!_game) {
                emit errorMessage("Game not initialized.");
                return;
            }
            
            if (!_game->grid().isValidMove(pid, piece, row, col)) {
                emit errorMessage("Invalid move.");
                return;
            }
            
            _game->grid().placePiece(pid, piece, row, col);
            emit piecePlaced(pid, row, col);

            if (_game->isGameOver()) {
                emit gameOver();
            }
        }


        QList<Game::PlayerRanking> BloqusWidget::getRanking() {
            if (!_game) {
                emit errorMessage("Game not initialized.");
                return {};
            }
            return _game->getRanking();
        }

        void BloqusWidget::onGameOver() {
            QList<Game::PlayerRanking> ranking = getRanking();
            QString result;
            for (const auto& rank : ranking) {
                result += QString("%1: %2 points\n").arg(rank.playerName).arg(rank.score);
            }
            emit showFinalRanking(result);
        }

    } // namespace Gui
} // namespace Bloqus
