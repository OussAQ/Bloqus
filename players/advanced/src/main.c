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
    /*
    uint8_t number_of_players, player_id;
    fgets(received, BUFFER_SIZE, stdin);
    sscanf(received, "%hhu %hhu", &number_of_players, &player_id);
    fprintf(stderr, "%hhu %hhu\n", number_of_players, player_id);
    fflush(stderr);
    if (player_id > number_of_players) {
        fprintf(stderr, "ERROR: Invalid player id (id %d for %d players)\n", player_id, number_of_players);
        fflush(stderr);
    }*/

    // Game board shape
    /*
    uint32_t rows, columns;
    fgets(received, BUFFER_SIZE, stdin);
    sscanf(received, "%u %u", &rows, &columns);
    Board board = board_create(rows, columns);*/

    // Game board
    /*
    for (uint32_t i = 0; i < rows; i++) {
        fgets(received, BUFFER_SIZE, stdin);
        for (uint32_t j = 0; j < columns; j++) {
            matrix_set_value(&board.matrix, i, j, received[j]);
        }
    }*/

    // Number of pieces
    /*
    uint8_t number_of_pieces;
    fgets(received, BUFFER_SIZE, stdin);
    sscanf(received, "%hhu", &number_of_pieces);
    Piece *pieces = (Piece *)malloc(sizeof(Piece) * number_of_pieces);
    if (!pieces) {
        fprintf(stderr, "ERROR: malloc() failed to allocate memory fot the array of pieces\n");
        fflush(stderr);
    }*/

    // Pieces
    /*
    uint8_t piece_id;
    uint32_t piece_height, piece_width;
    for (uint8_t n = 0; n < number_of_pieces; n++) {
        fgets(received, BUFFER_SIZE, stdin);
        sscanf(received, "%hhu %u %u", &piece_id, &piece_height, &piece_width);
        pieces[piece_id] = piece_create(piece_id, piece_height, piece_width);
        for (uint32_t i = 0; i < piece_height; i++) {
            fgets(received, BUFFER_SIZE, stdin);
            for (uint32_t j = 0; j < piece_width; j++) {
                matrix_set_value(&pieces[piece_id].matrix, i, j, received[j]);
            }
        }
    }*/

    // Initial transformations to the player's pieces
    /*
    unsigned int initial_rotations, initial_flip;
    fgets(received, BUFFER_SIZE, stdin);
    sscanf(received, "%u %u", &initial_rotations, &initial_flip);
    for (uint8_t i = 0; i < number_of_pieces; i++) {
        piece_rotate(&pieces[i], initial_rotations);
        piece_flip(&pieces[i], initial_flip);
    }*/

    uint32_t round = 0;
    while (!feof(stdin)) {
        fgets(received, BUFFER_SIZE, stdin);  // Read last moves of other players
        fprintf(stdout, "%d %d %d %d %d", 1, 0, 0, 0, 0);
        fflush(stdout);  // CAUTION : This is necessary

        fgets(received, BUFFER_SIZE, stdin);  // Read last moves of other players
        fprintf(stdout, "%d %d %d %d %d", 2, 1, 1, 0, 0);
        fflush(stdout);  // CAUTION : This is necessary

        fprintf(stderr, "stderr output");
        fflush(stderr);

        round++;

        // fprintf(stderr, "    Action: %s   Gas remaining: %d\n", action, gasLevel);
        // fflush(stderr);

        if (false) {  // (DISABLED) Force a segfault for testing purpose
            int *p = NULL;
            fprintf(stderr, "Good Bye!\n");
            fflush(stderr);
            *p = 0;
        }
    }

    return EXIT_SUCCESS;
}