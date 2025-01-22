
#include <QtDebug>
#include <QPalette>
#include <QPixmap>
#include <QBrush>
#include <QPainter>
#include <QFileDialog>
#include <QGraphicsSimpleTextItem>

#include "bloqus_game_game.h"
#include "bloqus_game_player.h"
#include "game_window.h"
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

        void BloqusWidget::newGame()
        {
            // 5 minutes
            const int allowed_time = 10 *30;

            if ( _game != 0 ) {
                _game->deleteLater();
                _game = 0;
            }

            // QDialog accepted
            _game = new Game::Game(this);
            _game->initialize(20, 4);
            for(int ind_player = 0; ind_player < 4; ++ind_player) {
                Game::Player_Id pid = Game::indexToPlayerId(ind_player);

                // Always computer player
                _game->createComputerPlayer(
                    pid,
                    QString("Player %1").arg(pid),
                    allowed_time);

            }
            this->setup(_game);
            this->showMaximized();
            _game->startGame();
        }

        void BloqusWidget::setup(Game::Game* g)
        {
            _ui->grid_view->setup(g);
            _game = g;
            _ui->splitter->setSizes(QList<int>() << 1000 << 10);
            connect(g,
                    SIGNAL(playerMoveAccepted(const::Bloqus::Game::Player_Move&)),
                    this,
                    SLOT(playerMoveAccepted(const::Bloqus::Game::Player_Move&)));
        }

        void BloqusWidget::closeWin()
        {
            _game->stopGame();
            this->close();
        }

        // =====================================================================

        void BloqusWidget::playerMoveAccepted(const::Bloqus::Game::Player_Move& pm)
        {
            if ( not pm.isValid() ) {
                return;
            }
            Game::Player* player = _game->player(pm.player());
            QString piece_name = Defaults::shapeName(pm.pieceShape());
            QColor col = Defaults::playerColor(player->id());
            col = col.lighter(125);
            QChar symbol;

            // player is always local
            symbol = QChar(0x2699);

            QString msg =
                tr("<font color=%5><b>%6</b>&nbsp;%1 plays <i>%2</i> at (%3, %4)</font>",
                   "'%1' is the player's name, "
                   "'%2' is the piece's name (translated already), "
                   "'%3' is the row, '%4' is the column, "
                   "'%5' is the color, don't care about it, "
                   "'%6' is a symbol, don't care about it.")
                    .arg(player->nickname())
                    .arg(piece_name)
                    .arg(pm.row()+1)
                    .arg(pm.col()+1)
                    .arg(col.name())
                    .arg(symbol);
        }

        bool BloqusWidget::validateMove(Game::Player_Id pid, const Game::Piece* piece, unsigned row, unsigned col, QString& feedback) const {
            if (row >= _game->grid().size() || col >= _game->grid().size()) {
                feedback = "Move out of bounds.";
                return false;
            }

            if (!_game->grid().isEmpty(row, col)) {
                feedback = "Cell is already occupied.";
                return false;
            }

            if (!_game->grid().allowedPlayer(pid, row, col)) {
                feedback = "Move not allowed.";
                return false;
            }

            feedback = "Move is valid.";
            return true;
        }

    } // namespace Gui
} // namespace Bloqus
