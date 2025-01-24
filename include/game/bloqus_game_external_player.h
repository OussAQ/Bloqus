#ifndef BLOQUS_GAME_EXTERNAL_PLAYER_H
#define BLOQUS_GAME_EXTERNAL_PLAYER_H

#include "bloqus_game_player.h"

namespace Bloqus
{
    namespace Game
    {

    class External_Player: public Player
    {
        Q_OBJECT
    public:
        External_Player(QObject* parent);
    };

    } // namespace Game
} // namespace Bloqus

#endif // BLOQUS_GAME_EXTERNAL_PLAYER_H
