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

        class BloqusWidget : public QWidget {
            Q_OBJECT

        public:
            static const unsigned int ALLOWED_TIME_5_MINUTES = 300;

            BloqusWidget(QWidget *parent = nullptr);

            void displayWaitingBoard(unsigned int numberOfPlayers);
            void newGame(unsigned int numberOfPlayers);
            Game::Player_Id addPlayer(const QString& name, unsigned int allowed_time);
            void startGame();

            void playerRotatePieceClockwise(Game::Player_Id pid, const Game::Piece_Shape pieceShape, unsigned int numberOfRotations);
            void playerFlipPiece(Game::Player_Id pid, const Game::Piece_Shape pieceShape, Qt::Orientation orientation);
            void playerPlayMove(Game::Player_Id pid, const Game::Piece_Shape pieceShape, unsigned row, unsigned col);
            // void validateMove(Game::Player_Id pid, const Game::Piece* piece, unsigned row, unsigned col);

            void closeWin();

        public slots:
            void onCurrentPlayerChanged(Game::Player_Id newPID);
            void onGameEnds();

        signals:
            void playerActionRejected(const QString& message);
            void playerMoveRejected(const QString& message);
            void errorMessage(const QString& message);
            void currentPlayerChanged(Game::Player_Id pid);
            void gameEnds();

        private:
            Ui::BloqusWidget* _ui;
            Game::Game* _game;

            unsigned int _playerIndexToAdd;
            QString _errorMessage;
        };

    } // namespace Gui
} // namespace Bloqus

#endif // BLOQUS_WIDGET_H
