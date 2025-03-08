#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#define MATRIX_H_IMPLEMENTATION
#include "matrix.h"
#undef MATRIX_H_IMPLEMENTATION
#include "board.h"
#include "piece.h"

#define BUFFER_SIZE 100

int main(void) {
    char received[BUFFER_SIZE];

    // Players and player id
    uint8_t number_of_players, player_id;
    fgets(received, BUFFER_SIZE, stdin);
    fprintf(stderr, "Received: %s", received);
    fflush(stderr);
    sscanf(received, "%hhu %hhu", &number_of_players, &player_id);
    if (player_id > number_of_players) {
        fprintf(stderr, "ERROR: Invalid player id (id %d for %d players)\n", player_id, number_of_players);
        fflush(stderr);
    }

    // Game board shape
    uint32_t rows, columns;
    fgets(received, BUFFER_SIZE, stdin);
    fprintf(stderr, "Received: %s", received);
    fflush(stderr);
    sscanf(received, "%u %u", &rows, &columns);
    Board board = board_create(rows, columns);

    // Game board
    for (uint32_t i = 0; i < rows; i++) {
        fgets(received, BUFFER_SIZE, stdin);
        fprintf(stderr, "Received: %s", received);
        fflush(stderr);
        for (uint32_t j = 0; j < columns; j++) {
            matrix_set_value(&board.matrix, i, j, received[j]);
        }
    }

    // Number of pieces
    uint8_t number_of_pieces;
    fgets(received, BUFFER_SIZE, stdin);
    fprintf(stderr, "Received: %s", received);
    fflush(stderr);
    sscanf(received, "%hhu", &number_of_pieces);
    Piece *pieces = (Piece *)malloc(sizeof(Piece) * number_of_pieces);
    if (!pieces) {
        fprintf(stderr, "ERROR: malloc() failed to allocate memory fot the array of pieces\n");
        fflush(stderr);
    }

    // Pieces
    uint8_t piece_id;
    uint32_t piece_height, piece_width;
    for (uint8_t n = 0; n < number_of_pieces; n++) {
        fgets(received, BUFFER_SIZE, stdin);
        fprintf(stderr, "Received: %s", received);
        fflush(stderr);
        sscanf(received, "%hhu %u %u", &piece_id, &piece_height, &piece_width);
        pieces[n] = piece_create(piece_id, piece_height, piece_width);
        for (uint32_t i = 0; i < piece_height; i++) {
            fgets(received, BUFFER_SIZE, stdin);
            fprintf(stderr, "Received: %s", received);
            fflush(stderr);
            for (uint32_t j = 0; j < piece_width; j++) {
                matrix_set_value(&pieces[n].matrix, i, j, received[j]);
            }
        }
    }

    fprintf(stderr, "-------------");
    fflush(stderr);
    uint32_t round = 0;
    uint32_t row, column;
    Piece *piece;
    while (!feof(stdin)) {
        fgets(received, BUFFER_SIZE, stdin);  // Read last moves of other players

        fprintf(stderr, "Received: %s", received);
        fflush(stderr);
        switch (round) {
            case 0:
                piece = &pieces[0];
                row = 0;
                column = 0;
                fprintf(stdout, "%d %d %d %d %d", piece->id, row, column, piece->rotations, piece_get_flip(piece));
                fflush(stdout);  // CAUTION : This is necessary
                break;
            case 1:
                piece = &pieces[1];
                row = 1;
                column = 1;
                fprintf(stdout, "%d %d %d %d %d", piece->id, row, column, piece->rotations, piece_get_flip(piece));
                fflush(stdout);  // CAUTION : This is necessary
                break;
            case 2:
                piece = &pieces[2];
                row = 2;
                column = 3;
                fprintf(stdout, "%d %d %d %d %d", piece->id, row, column, piece->rotations, piece_get_flip(piece));
                fflush(stdout);  // CAUTION : This is necessary
                break;
            default:
                break;
        }


        round++;

        if (false) {  // (DISABLED) Force a segfault for testing purpose
            int *p = NULL;
            fprintf(stderr, "Good Bye!\n");
            fflush(stderr);
            *p = 0;
        }
    }

    return EXIT_SUCCESS;
}