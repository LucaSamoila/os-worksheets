#ifndef BOARD_H
#define BOARD_H

#define BOARD_SIZE 3

typedef struct {
    char cells[BOARD_SIZE * BOARD_SIZE];
} Board;

void board_init(Board *b);
void board_print(const Board *b);
int  board_place(Board *b, int pos, char player);
char board_winner(const Board *b);
int  board_full(const Board *b);

#endif