#include "board.h"
#include "matrix.h"

#include <assert.h>

Board board_create(uint32_t rows, uint32_t columns){
    return (Board){
        .matrix = matrix_create_initialized(rows, columns, '#'),
    };
}

bool board_valid_coordinates(Board *board, uint32_t row, uint32_t column){
    assert(board);

    return (row < board->matrix.rows) && (column < board->matrix.columns);
}

void board_destroy(Board *board){
    if (!board) {
        return;
    }
    matrix_destroy(&board->matrix);
}