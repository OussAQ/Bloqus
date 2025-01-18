
// -- utf8 --
/*
  Bloqus
  Copyright Yves Bailly 2009
  yves.bailly@laposte.net

Ce logiciel est un programme informatique permettant de jouer au jeu
Blokus, s'inspirant du produit de la société Sekkoïa : http://www.blokus.com/

Ce logiciel est régi par la licence CeCILL soumise au droit français et
respectant les principes de diffusion des logiciels libres. Vous pouvez
utiliser, modifier et/ou redistribuer ce programme sous les conditions
de la licence CeCILL telle que diffusée par le CEA, le CNRS et l'INRIA
sur le site "http://www.cecill.info".

En contrepartie de l'accessibilité au code source et des droits de copie,
de modification et de redistribution accordés par cette licence, il n'est
offert aux utilisateurs qu'une garantie limitée.  Pour les mêmes raisons,
seule une responsabilité restreinte pèse sur l'auteur du programme,  le
titulaire des droits patrimoniaux et les concédants successifs.

À cet égard  l'attention de l'utilisateur est attirée sur les risques
associés au chargement,  à l'utilisation,  à la modification et/ou au
développement et à la reproduction du logiciel par l'utilisateur étant
donné sa spécificité de logiciel libre, qui peut le rendre complexe à
manipuler et qui le réserve donc à des développeurs et des professionnels
avertis possédant  des  connaissances  informatiques approfondies.  Les
utilisateurs sont donc invités à charger  et  tester  l'adéquation  du
logiciel à leurs besoins dans des conditions permettant d'assurer la
sécurité de leurs systèmes et ou de leurs données et, plus généralement,
à l'utiliser et l'exploiter dans les mêmes conditions de sécurité.

Le fait que vous puissiez accéder à cet en-tête signifie que vous avez
pris connaissance de la licence CeCILL, et que vous en avez accepté les
termes.
*/
/*
  Bloqus
  Copyright Yves Bailly 2009
  yves.bailly@laposte.net

This software is a computer program whose purpose is to play the game Blokus,
inpired by the product from the society Sekkoïa: http://www.blokus.com/

This software is governed by the CeCILL license under French law and
abiding by the rules of distribution of free software.  You can  use,
modify and/ or redistribute the software under the terms of the CeCILL
license as circulated by CEA, CNRS and INRIA at the following URL
"http://www.cecill.info".

As a counterpart to the access to the source code and  rights to copy,
modify and redistribute granted by the license, users are provided only
with a limited warranty  and the software's author,  the holder of the
economic rights,  and the successive licensors  have only  limited
liability.

In this respect, the user's attention is drawn to the risks associated
with loading,  using,  modifying and/or developing or reproducing the
software by the user in light of its specific status of free software,
that may mean  that it is complicated to manipulate,  and  that  also
therefore means  that it is reserved for developers  and  experienced
professionals having in-depth computer knowledge. Users are therefore
encouraged to load and test the software's suitability as regards their
requirements in conditions enabling the security of their systems and/or
data to be ensured and,  more generally, to use and operate it in the
same conditions as regards security.

The fact that you are presently reading this means that you have had
knowledge of the CeCIL license and that you accept its terms.
*/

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
#include "ui_game_window.h"
#include "bloqus_gui.h"
#include "bloqus_gui_game_scene.h"

namespace Bloqus
{
  namespace Gui
  {
    Game_Window::Game_Window(QWidget* parent):
        QDialog(parent),
        ui(new Ui::Game_Window),
        game_game(0)
    {
      this->ui->setupUi(this);
      QPalette pal;

      // From main menu
      Options::init();/*
      QTranslator *trans_en = new QTranslator(qApp);
      trans_en->load(":/i18n/bloqus_en");
      QCoreApplication::installTranslator(this->trans_en);
      Options::settings().setValue("language", "en");
      Options::settings().sync();*/

      pal.setBrush(QPalette::Base,
                   QBrush(QPixmap(":/images/marble_black_128")));
      pal.setBrush(QPalette::Text,
                   QBrush(QPixmap(":/images/marble_white_64")));

      pal.setBrush(QPalette::Window,
                   QBrush(QPixmap(":/images/grey_bg")));

    }

    void Game_Window::newGame()
    {
        // 5 minutes
        const int allowed_time = 10 *30;

      if ( this->game_game != 0 ) {
        this->game_game->deleteLater();
        this->game_game = 0;
      }

      // QDialog accepted
        this->game_game = new Game::Game(this);
        this->game_game->initialize(20, 4);
        for(int ind_player = 0; ind_player < 4; ++ind_player) {
            Game::Player_Id pid = Game::indexToPlayerId(ind_player);

            // Always computer player
            this->game_game->createComputerPlayer(
                pid,
                QString("Player %1").arg(pid),
                allowed_time);

        }
        this->setup(this->game_game);
        this->showMaximized();
        this->game_game->startGame();
    }

    // =====================================================================

    void Game_Window::setup(Game::Game* g)
    {
      this->ui->grid_view->setup(g);
      this->game_game = g;
      this->ui->splitter->setSizes(QList<int>() << 1000 << 10);
      connect(g,
              SIGNAL(playerMoveAccepted(const::Bloqus::Game::Player_Move&)),
              this,
              SLOT(playerMoveAccepted(const::Bloqus::Game::Player_Move&)));
    }

    // =====================================================================

    void Game_Window::closeWin()
    {
      this->game_game->stopGame();
      this->close();
    }

    // =====================================================================

    void Game_Window::playerMoveAccepted(const::Bloqus::Game::Player_Move& pm)
    {
      if ( not pm.isValid() )
      {
        return;
      }
      Game::Player* player = this->game_game->player(pm.player());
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

} // namespace Gui
} // namespace Bloqus

