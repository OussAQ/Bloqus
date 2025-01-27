#include <QCoreApplication>

#include "bloqus_game_external_player.h"
#include "bloqus_game.h"
#include "bloqus_game_game.h"
#include "bloqus_game_piece.h"

namespace Bloqus
{
    namespace Game
    {

    External_Player::External_Player(QObject* parent):
        Player(parent)
    {}

    bool External_Player::isExternal() const
    {
        return true;
    }

    void External_Player::suggestMove(Piece_Shape pieceShape, int row, int col)
    {
        if (not this->isCurrent()) {
            return;
        }

        Player_Suggest_Move_Event* psm = new Player_Suggest_Move_Event(
            this->id(), pieceShape, row, col
        );
        QCoreApplication::postEvent(this->game(), psm);
    }

    } // namespace Game
} // namespace Bloqus
