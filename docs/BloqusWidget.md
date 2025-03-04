# Bloqus Widget

## Description

The `BloqusWidget` class (bloqus_widget.h/.cpp files) should contain all the necessary methods you need to control a game of Bloqus.

## How to use the widget

In the following sections, the `BloqusWidget` is supposed to have been defined as:

```cpp
BloqusWidget *bloqusWidget = new BloqusWidget();
```

### Start a new game

1. Setup a new game with the wanted number of players

```cpp
void BloqusWidget::newGame(unsigned int numberOfPlayers);
```

2. Add players to the game

```cpp
// External player that you will control
Bloqus::Game::Player_Id BloqusWidget::addExternalPlayer(const QString& name, unsigned int allowed_time);

// Built-in automatic player
Bloqus::Game::Player_Id BloqusWidget::addComputerPlayer(const QString& name, unsigned int allowed_time);
```

(only external players should be added)

3. Start the game

```cpp
void BloqusWidget::startGame();
```

#### Example

```cpp
BloqusWidget *bloqusWidget = new BloqusWidget();
Bloqus::Game::Player_Id pid1, pid2, pid3, pid4;

bloqusWidget->newGame(4);
pid1 = bloqusWidget->addExternalPlayer("Alain", BloqusWidget::ALLOWED_TIME_5_MINUTES);
pid2 = bloqusWidget->addExternalPlayer("Karim", BloqusWidget::ALLOWED_TIME_5_MINUTES);
pid3 = bloqusWidget->addExternalPlayer("Régis", BloqusWidget::ALLOWED_TIME_5_MINUTES);
pid4 = bloqusWidget->addExternalPlayer("Clara", BloqusWidget::ALLOWED_TIME_5_MINUTES);
bloqusWidget->startGame();
```

### Player ID (pid)

The two methods to add a player return `Bloqus::Game::Player_Id`. These pids refer to the position of the player on the board. These pids are important because of the inital flips applied to pieces of a player (see [Piece shapes](#piece-shapes))

1. PID 1 is the player on the top left corner

2. PID 2 is the player on the top right corner

3. PID 3 is the player on the bottom right corner

4. PID 4 is the player on the bottom left corner

### Piece shapes

Each of the players have the same pieces. But because of their position on the board, they don't all have the same modifications initially applied. 

1. The piece shapes of the top left player are the "base shapes"

2. The player on the top right corner has the base shapes with a horizontal flip already applied.

3. The player on the bottom right corner has the base shapes with a horizontal flip and a vertical flip already applied.

4. The player on the bottom left corner has the base shapes with a vertical flip already applied.

Available pieces (in their "base shape") are:

```
Mono:
"@"

Duo:
"@@"

Trio_I:
"@"
"@"
"@"

Trio_L:
"@@"
" @"

Tetra_I:
"@@@@"

Tetra_L:
" @"
" @"
"@@"

Tetra_O:
"@@"
"@@"

Tetra_S:
" @@"
"@@ "

Tetra_T:
"@@@"
" @ "

Penta_F:
" @ "
"@@@"
"@  "

Penta_I:
"@"
"@"
"@"
"@"
"@"

Penta_L:
"@@"
"@ "
"@ "
"@ "

Penta_N:
" @"
"@@"
"@ "
"@ "

Penta_P:
"@@@"
" @@"

Penta_T:
"@  "
"@@@"
"@  "

Penta_U:
"@ @"
"@@@"

Penta_V:
"@  "
"@  "
"@@@"

Penta_W:
" @@"
"@@ "
"@  "

Penta_X:
" @ "
"@@@"
" @ "

Penta_Y:
"@ "
"@ "
"@@"
"@ "

Penta_Z
" @@"
" @ "
"@@ "
```

### Player actions & moves

External players have to receive orders ("actions" and "moves").

1. An action can be rotating a piece, or flipping a piece. A player can execute any number of actions during its turn.

```cpp
void BloqusWidget::playerRotatePieceClockwise(Bloqus::Game::Player_Id pid, const Bloqus::Game::Piece_Shape pieceShape, unsigned int numberOfRotations);
void BloqusWidget::playerFlipPiece(Bloqus::Game::Player_Id pid, const Bloqus::Game::Piece_Shape pieceShape, Qt::Orientation orientation);
```

2. A move refers to actually placing a piece on the board, with the actions applied (rotations and flips). Playing a move makes the game to change player. If the player asks for an illegal move, the piece will not be placed and the player will therefore "loose" a turn.

```cpp
void BloqusWidget::playerPlayMove(Game::Player_Id pid, const Game::Piece_Shape pieceShape, unsigned row, unsigned col);
```

### Get player points

You can get the current points of a player at any time during a game:

```cpp
unsigned int BloqusWidget::getPoints(Bloqus::Game::Player_Id pid);
```

```cpp
unsigned int player1Score = bloqusWidget->getPoints(pid1);
```

### Signals

The `BloqusWidget` emits signals:

```cpp
void playerActionRejected(const QString& message);
void playerMoveRejected(const QString& message);
void errorMessage(const QString& message);
void currentPlayerChanged(Bloqus::Game::Player_Id pid);
void gameEnds();
```

