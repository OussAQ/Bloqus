# Smart Bloqus External Player

This is a smart external player for the Bloqus game. It implements a strategic AI that makes intelligent moves and follows the game protocol.

## Features

- Correctly implements the Bloqus game protocol for external players
- Places pieces on valid positions following game rules
- Uses strategic scoring to choose optimal moves
- Takes into account:
  - Piece size/value
  - Board position (proximity to center)
  - Creating future opportunities
  - Randomization for variety

## Compilation

To compile the player, simply run:

```
make
```

This will produce an executable called `smart_player`.

If you don't have `make` available, you can compile manually with:

```
gcc -Wall -Wextra -g -std=c99 smart_player.c -o smart_player -lm
```

## Usage

The `smart_player` executable can be selected as an external player in the Bloqus UI:

1. In the Bloqus Arena interface, click "Add External Player"
2. Browse and select the `smart_player` executable
3. Give it a name
4. Start the match

## How it Works

The player works by:

1. Reading the initial game state (board and available pieces)
2. Waiting for move requests from the Bloqus game
3. When prompted for a move:
   - Generating all valid moves
   - Evaluating each move with a scoring function
   - Selecting the highest-scoring move
   - Sending the move back to the game

The evaluation function considers:
- The value of the piece (larger pieces are preferred)
- How close the move is to the center of the board
- How many corner connections it creates for future moves
- A small random factor to avoid repetitive play

## Debugging

The player outputs debug information to stderr. This will be visible in the Bloqus Arena log. 