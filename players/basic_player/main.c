#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#define BUFFER_SIZE 20

/*
receive:
MOVE_REQUEST

send:
piece_id x y
*/

int main(void) {
    char received[BUFFER_SIZE];

    int round = 0;
    char send[BUFFER_SIZE];

    while (!feof(stdin)) {
        round++;
        fprintf(stderr, "=== ROUND %d\n", round);
        fflush(stderr);

        fgets(received, BUFFER_SIZE, stdin);  // Read positions of pilots

        int piece_id = 1;
        int x = 0;
        int y = 0;

        // Write the acceleration request to the race manager (stdout)
        sprintf(send, "%d %d %d 0 0", piece_id, x, y);
        fprintf(stdout, "%s", send);
        fflush(stdout);  // CAUTION : This is necessary

        // fprintf(stderr, "    Action: %s   Gas remaining: %d\n", action, gasLevel);
        // fflush(stderr);

        if (0 && round > 46) {  // (DISABLED) Force a segfault for testing purpose
            int* p = NULL;
            fprintf(stderr, "Good Bye!\n");
            fflush(stderr);
            *p = 0;
        }
    }

    return EXIT_SUCCESS;
}