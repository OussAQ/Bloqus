#include "bloqus_widget.h"

namespace Bloqus {
namespace Game {

Bloqus_Widget::Bloqus_Widget(Grid* grid) : gameGrid(grid) {}

bool Bloqus_Widget::validateMove(Player_Id pid, const Piece* piece, unsigned row, unsigned col, QString& feedback) const {
    if (!gameGrid) {
        feedback = "Grid not initialized.";
        return false;
    }
    
    if (row >= gameGrid->size() || col >= gameGrid->size()) {
        feedback = "Move out of bounds.";
        return false;
    }
    
    if (!gameGrid->isEmpty(row, col)) {
        feedback = "Cell is already occupied.";
        return false;
    }
    
    if (!gameGrid->allowedPlayer(pid, row, col)) {
        feedback = "Move not allowed.";
        return false;
    }
    
    feedback = "Move is valid.";
    return true;
}

} // namespace Game
} // namespace Bloqus
