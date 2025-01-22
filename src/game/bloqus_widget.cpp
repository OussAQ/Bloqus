
#include <QtDebug>
#include <QPalette>
#include <QPixmap>
#include <QBrush>
#include <QPainter>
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
            QDialog(parent),
            _ui(new Ui::BloqusWidget),
            _game(0)
        {
            _ui->setupUi(this);

            QPalette pal;
            Options::init();

            pal.setBrush(QPalette::Base,
                         QBrush(QPixmap(":/images/marble_black_128")));
            pal.setBrush(QPalette::Text,
                         QBrush(QPixmap(":/images/marble_white_64")));
            pal.setBrush(QPalette::Window,
                         QBrush(QPixmap(":/images/grey_bg")));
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

        bool BloqusWidget::addPlayer(const QString& name, unsigned int allowed_time)
        {
            if (_game->nbPlayers() == _playerIndexToAdd) {
                setErrorMessage(QString("%1 players were already added")
                                    .arg(_playerIndexToAdd)
                                );
                return false;
            }

            Game::Player_Id pid = Game::indexToPlayerId(_playerIndexToAdd);
            _game->createComputerPlayer(pid, name, allowed_time);
            _playerIndexToAdd += 1;
            return true;
        }

        bool BloqusWidget::startGame()
        {
            if (_game == 0) {
                setErrorMessage(QString("Could not start the game. Create a new game first."));
                return false;
            } else if (_game->nbPlayers() != _playerIndexToAdd) {
                setErrorMessage(QString("%1 players were expected but %2 were added")
                                    .arg(_game->nbPlayers())
                                    .arg(_playerIndexToAdd)
                                );
                return false;
            }

            this->setup(_game);
            this->showMaximized();
            _game->startGame();
            return true;
        }

        void BloqusWidget::setup(Game::Game* g)
        {
            _ui->grid_view->setup(g);
        }

        void BloqusWidget::closeWin()
        {
            _game->stopGame();
            this->close();
        }

        void BloqusWidget::setErrorMessage(const QString& message)
        {
            _errorMessage = message;
        }

        QString BloqusWidget::getErrorMessage() const
        {
            return _errorMessage;
        }

        bool BloqusWidget::validateMove(Game::Player_Id pid, const Game::Piece* piece, unsigned row, unsigned col) {
            if (row >= _game->grid().size() || col >= _game->grid().size()) {
                setErrorMessage(QString("Move out of bounds."));
                return false;
            }

            if (!_game->grid().isEmpty(row, col)) {
                setErrorMessage(QString("Cell is already occupied."));
                return false;
            }

            if (!_game->grid().allowedPlayer(pid, row, col)) {
                setErrorMessage(QString("Move not allowed."));
                return false;
            }

            setErrorMessage(QString("Move is valid."));
            return true;
        }

    } // namespace Gui
} // namespace Bloqus
