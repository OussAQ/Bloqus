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
            static const unsigned int ALLOWED_TIME_5_MINUTES = 300;

            BloqusWidget(QWidget *parent = nullptr);
            void newGame(unsigned int numberOfPlayers);
            Game::Player_Id addPlayer(const QString& name, unsigned int allowed_time);
            void startGame();
            QString getErrorMessage() const;

            void validateMove(Game::Player_Id pid, const Game::Piece* piece, unsigned row, unsigned col);

        protected:
            void setErrorMessage(const QString& message);

        public slots:
            void closeWin();

        signals:
            void errorMessage(const QString& message);

        private:
            Ui::BloqusWidget* _ui;
            Game::Game* _game;

            unsigned int _playerIndexToAdd;
            QString _errorMessage;
        };

    } // namespace Gui
} // namespace Bloqus

#endif // BLOQUS_WIDGET_H
