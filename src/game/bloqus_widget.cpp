#include "bloqus_widget.h"
#include "bloqus_game.h"
#include "bloqus_game_grid.h"

namespace Bloqus {

BloqusWidget::BloqusWidget(QWidget *parent) : QMainWindow(parent)
{
    _game = new Game::Game();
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

BloqusWidget::~BloqusWidget() {}

} // namespace Bloqus
