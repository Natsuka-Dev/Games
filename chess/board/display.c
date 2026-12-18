#include <ncursesw/curses.h>

#include "../all.h"

void display_pieces(t_game *game) {
    unsigned int    count = 0;
    unsigned int    x = 0;
    unsigned int    y = 0;

    for (int k = 0; k < 8; k++) { /* All of the pieces */
        for (int i = 0; i < 8; i++) {
            for (int z = 0; z < 5; z++) {
                y = k * 5 + z;
                x = i * 13 + 7;
                int pair = (count & 1) + 1;
                if (k == game->selected.row && i == game->selected.col)
                    pair += 9;
                attron(COLOR_PAIR(pair) | A_BOLD);
                mvaddnwstr(y, x, drawings[game->board[k][i].color][game->board[k][i].type][z], 13);
                attroff(COLOR_PAIR(pair) | A_BOLD);
            }
            count++;
        }
        count++;
    }
}

void display_menu(void) {
    for (int p = 0; p < 40; p++) { /* Digits (left side) */
        attron(COLOR_PAIR(7));
        mvaddwstr(p, 0, DIGITS[p]);
        attroff(COLOR_PAIR(7));
    }
    for (int q = 0; q < 3; q++) { /* Letters (bottom) */
        attron(COLOR_PAIR(7));
        mvaddwstr(q + 40, 0, LETTERS[q]);
        attroff(COLOR_PAIR(7));
    }
    for (int h = 0; h < 3; h++) { /* EPICHESS */
        attron(COLOR_PAIR(7));
        mvaddwstr(4 + h, 123, TITLE[h]);
        attroff(COLOR_PAIR(7));
    }
}
