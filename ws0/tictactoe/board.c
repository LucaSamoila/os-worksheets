#include <stdio.h>
#include "board.h"

void board_init(Board *b) {
    for (int i = 0; i < BOARD_SIZE * BOARD_SIZE; i++) {
        b->cells[i] = ' ';
    }
}

void board_print(const Board *b) {
    printf("\n");
    for (int row = 0; row < BOARD_SIZE; row++) {
        printf(" %c | %c | %c \n",
               b->cells[row * 3], b->cells[row * 3 + 1], b->cells[row * 3 + 2]);
        if (row < BOARD_SIZE - 1) {
            printf("---+---+---\n");
        }
    }
    printf("\n");
}

int board_place(Board *b, int pos, char player) {
    if (pos < 1 || pos > 9) {
        return 0;
    }
    if (b->cells[pos - 1] != ' ') {
        return 0;
    }
    b->cells[pos - 1] = player;
    return 1;
}

char board_winner(const Board *b) {
    static const int lines[8][3] = {
        {0, 1, 2}, {3, 4, 5}, {6, 7, 8},
        {0, 3, 6}, {1, 4, 7}, {2, 5, 8},
        {0, 4, 8}, {2, 4, 6}
    };
    for (int i = 0; i < 8; i++) {
        char a = b->cells[lines[i][0]];
        if (a != ' ' &&
            a == b->cells[lines[i][1]] &&
            a == b->cells[lines[i][2]]) {
            return a;
        }
    }
    return ' ';
}

int board_full(const Board *b) {
    for (int i = 0; i < BOARD_SIZE * BOARD_SIZE; i++) {
        if (b->cells[i] == ' ') {
            return 0;
        }
    }
    return 1;
}