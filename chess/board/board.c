#include <stdlib.h>
#include <ncursesw/curses.h>
#include <stdbool.h>

#include "../all.h"

#define ROWS 5
#define COLS 13



void init_pieces(t_board **chessboard) {
    for (int i = 1; i < 7; i++) {
        for (int k = 0; k < 8; k++) {
            if (i == 1) {
                chessboard[i][k].piece = B_PAWN;
                chessboard[i][k].is_free = false;
                chessboard[i][k].color = 1;
            }
            else if (i == 6) {
                chessboard[i][k].piece = W_PAWN;
                chessboard[i][k].is_free = false;
                chessboard[i][k].color = 0;
            }
            else {
            chessboard[i][k].piece = EMPTY;
            chessboard[i][k].is_free = true;
            chessboard[i][k].color = 0;
            }
        }
    }
    for (int m = 0; m < 8; m++) {
        chessboard[0][m].is_free = false;
        chessboard[0][m].color = 1;
        chessboard[7][m].is_free = false;
        chessboard[7][m].color = 0;

    }
    chessboard[0][0].piece = B_ROOK;
    chessboard[0][1].piece = B_KNIGHT;
    chessboard[0][2].piece = B_BISHOP;
    chessboard[0][3].piece = B_QUEEN;
    chessboard[0][4].piece = B_KING;
    chessboard[0][5].piece = B_BISHOP;
    chessboard[0][6].piece = B_KNIGHT;
    chessboard[0][7].piece = B_ROOK;

    chessboard[7][0].piece = W_ROOK;
    chessboard[7][1].piece = W_KNIGHT;
    chessboard[7][2].piece = W_BISHOP;
    chessboard[7][3].piece = W_QUEEN;
    chessboard[7][4].piece = W_KING;
    chessboard[7][5].piece = W_BISHOP;
    chessboard[7][6].piece = W_KNIGHT;
    chessboard[7][7].piece = W_ROOK;
}

t_board **board_creation(void) {
    t_board **chessboard;

    chessboard = malloc(8 * sizeof(t_board *));
    if (!chessboard)
        return (0);
    for (int i = 0; i < 8; i++) {
        chessboard[i] = malloc(8 * sizeof(t_board));
        if (!chessboard[i])
            return (0);
    }
    init_pieces(chessboard);
    return (chessboard);
}

void board_display(t_board **chessboard) {
    unsigned int    x = 0;
    unsigned int    y = 0;
    unsigned int    count = 0;

    for (int p = 0; p < 40; p++) {
        attron(COLOR_PAIR(7));
        mvaddwstr(p, 0, DIGITS[p]);
        attroff(COLOR_PAIR(7));
    }
    for (int k = 0; k < 8; k++) {
        for (int i = 0; i < 8; i++) {
            for (int z = 0; z < 5; z++) {
                y = k * 5 + z;
                x = i * 13 + 7;
                attron(COLOR_PAIR((count & 1) + ((chessboard[k][i].color == 1) * 2) + 1));
                mvaddnwstr(y, x, chessboard[k][i].piece[z], 13);
                attroff(COLOR_PAIR((count & 1) + ((chessboard[k][i].color == 1) * 2) + 1));
            }
            count++;
        }
        count++;
    }
    for (int q = 0; q < 3; q++) {
        attron(COLOR_PAIR(7));
        mvaddwstr(q + 40, 0, LETTERS[q]);
        attroff(COLOR_PAIR(7));
    }
}

void move_board(wint_t key, unsigned int *pos) {
    if (key == KEY_RIGHT && pos[0] < 7)
        pos[0] += 1;
    else if (key == KEY_LEFT && pos[0])
        pos[0] -= 1;
    else if (key == KEY_UP && pos[1])
        pos[1] -= 1;
    else if (key == KEY_DOWN && pos[1] < 7)
        pos[1] += 1;
    for (int z = 0; z < 4; z++) {
        attron(COLOR_PAIR(5 + ((pos[0] + pos[1]) & 1)));
        mvaddnwstr(pos[1] * ROWS + (z / 2) * (ROWS - 1),
                   pos[0] * COLS + (z % 2) * (COLS - 1) + 7, CURSOR[z], 1);
        attroff(COLOR_PAIR(5 + ((pos[0] + pos[1]) & 1)));
    }
}
