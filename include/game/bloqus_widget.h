#ifndef BLOQUS_WIDGET_H
#define BLOQUS_WIDGET_H

#include <QMainWindow>
#include <QDialog>

#include "bloqus_game.h"
#include "bloqus_game_game.h"

namespace Ui {
    class BloqusWidget;
} // namespace Ui

namespace Bloqus {

    namespace Game {
        class Game;
    } // namespace Game

    namespace Gui {

        class BloqusWidget : public QDialog {
            Q_OBJECT

        public:
            BloqusWidget(QWidget *parent = nullptr);
            void newGame();
            void setup(Game::Game* g);

            bool validateMove(Game::Player_Id pid, const Game::Piece* piece, unsigned row, unsigned col, QString& feedback) const;

        public slots:
            void closeWin();

        protected slots:
            void playerMoveAccepted(const::Bloqus::Game::Player_Move&);

        private:
            Ui::BloqusWidget* _ui;
            Game::Game* _game;
        };

    } // namespace Gui
} // namespace Bloqus

#endif // BLOQUS_WIDGET_H
