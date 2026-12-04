#include <stdio.h>
#include "board.h"

int main(void) {
    Board board;
    board_init(&board);

    char player = 'X';
    char line[64];

    while (1) {
        board_print(&board);
        printf("Player %c, choose a square (1-9): ", player);

        if (fgets(line, sizeof line, stdin) == NULL) {
            return 0;ssh your.name@live.uwe.ac.uk@csctcloud.uwe.ac.uk
        }

        int pos;
        if (sscanf(line, "%d", &pos) != 1 || !board_place(&board, pos, player)) {
            printf("Invalid move, try again.\n");
            continue;
        }

        char winner = board_winner(&board);
        if (winner != ' ') {
            board_print(&board);
            printf("Player %c wins!\n", winner);
            break;
        }
        if (board_full(&board)) {
            board_print(&board);
            printf("It's a draw!\n");
            break;
        }

        player = (player == 'X') ? 'O' : 'X';
    }
    return 0;
}