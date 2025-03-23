#ifndef BOARD_H
#define BOARD_H

#include <stdbool.h>
#include <stdint.h>

#include "matrix.h"

typedef struct board {
    matrix_t matrix;
} Board;

Board board_create(uint32_t rows, uint32_t columns);

bool board_valid_coordinates(Board *board, uint32_t row, uint32_t column);

void board_destroy(Board *board);

#endif  // BOARD_H