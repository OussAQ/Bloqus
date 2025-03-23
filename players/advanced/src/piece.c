#include "piece.h"

#include <assert.h>
#include <stdbool.h>

Piece piece_create(uint8_t id, uint32_t rows, uint32_t columns) {
    return (Piece){
        .id = id,
        .rotations = 0,
        .horizontal_flip = false,
        .vertical_flip = false,
        .available = true,
        .matrix = matrix_create_initialized(rows, columns, PIECE_EMPTY),
    };
}

void piece_rotate(Piece *piece, uint8_t number_of_rotations) {
    for (uint8_t i = 0; i < number_of_rotations; i++) {
        matrix_rotate(&piece->matrix);
        piece->rotations = (piece->rotations + 1) % 4;
    }
}

void piece_flip(Piece *piece, PieceFlip flip) {
    switch (flip) {
        case NO_FLIP:
            return;
        case HORIZONTAL_FLIP:
            matrix_reverse_rows(&piece->matrix);
            piece->horizontal_flip = !piece->horizontal_flip;
            return;
        case VERTICAL_FLIP:
            matrix_reverse_columns(&piece->matrix);
            piece->vertical_flip = !piece->vertical_flip;
            return;
        case BOTH_FLIP:
            matrix_reverse_columns(&piece->matrix);
            piece->vertical_flip = !piece->vertical_flip;
            matrix_reverse_rows(&piece->matrix);
            piece->horizontal_flip = !piece->horizontal_flip;
            return;
        default:
            fprintf(stderr, "error at piece_flip(): invalid flip direction, nothin was done\n");
            fflush(stderr);
            return;
    }
}

PieceFlip piece_get_flip(Piece *piece) {
    PieceFlip flip = NO_FLIP;
    if (piece->horizontal_flip && piece->vertical_flip) {
        flip = BOTH_FLIP;
    } else if (piece->horizontal_flip) {
        flip = HORIZONTAL_FLIP;
    } else if (piece->vertical_flip) {
        flip = VERTICAL_FLIP;
    }
    return flip;
}

void piece_destroy(Piece *piece) {
    matrix_destroy(&piece->matrix);
    piece->available = true;
}