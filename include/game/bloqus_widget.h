#ifndef BLOQUS_WIDGET_H
#define BLOQUS_WIDGET_H

#include <QMainWindow>

#include "bloqus_game_game.h"

namespace Bloqus {

class BloqusWidget : public QMainWindow {
    Q_OBJECT
public:
    BloqusWidget(QWidget *parent = nullptr);
    bool validateMove(Game::Player_Id pid, const Game::Piece* piece, unsigned row, unsigned col, QString& feedback) const;
    ~BloqusWidget();

public slots:

signals:

private:
    Game::Game* _game;
};

} // namespace Bloqus

#endif // BLOQUS_WIDGET_H
