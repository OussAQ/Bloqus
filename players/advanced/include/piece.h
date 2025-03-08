#ifndef PIECE_H
#define PIECE_H

#include <stdbool.h>

#include "board.h"
#include "matrix.h"

#define PIECE_EMPTY ' '
#define PIECE_BLOCK '@'

typedef struct piece {
    uint8_t rotations;
    bool horizontal_flip;
    bool vertical_flip;
    uint8_t id;
    matrix_t matrix;
    bool available;
} Piece;

typedef enum pieceflip {
    NO_FLIP = 0,
    HORIZONTAL_FLIP = 1,
    VERTICAL_FLIP = 2,
    BOTH_FLIP = 3,
} PieceFlip;

Piece piece_create(uint8_t id, uint32_t rows, uint32_t columns);

void piece_rotate(Piece *piece, uint8_t number_of_rotations);
void piece_flip(Piece *piece, PieceFlip flip);
PieceFlip piece_get_flip(Piece *piece);

void piece_destroy(Piece *piece);

#endif  // PIECE_H
