#include <ncursesw/curses.h>
#include <string.h>

#include "../all.h"

void game_infos(t_game *game) {
    char *pieces[7] = { "NONE", "PAWN", "KNIGHT", "BISHOP", "ROOK", "QUEEN", "KING" };
    char *color[3] = { "WHITE", "BLACK" };
    mvprintw(9, 122, "CURSOR       SELECTED");
    mvprintw(11, 122, "row -> %d    row -> %d", game->cursor.row, game->selected.row);
    mvprintw(12, 122, "col -> %d    col -> %d", game->cursor.col, game->selected.col);
    mvprintw(9, 148, "   PIECE          INFOS");
    mvprintw(11, 148, "Type: %s", pieces[game->board[game->cursor.row][game->cursor.col].type]);
    mvprintw(12, 148, "Color: %s", !strcmp((pieces[game->board[game->cursor.row][game->cursor.col].type]), "NONE") ? "NONE" : color[game->board[game->cursor.row][game->cursor.col].color]);
    mvprintw(11, 165, "Moves: %d", game->moves);
    mvprintw(12, 165, "Turn: %s", game->turn == 0 ? "WHITE" : "BLACK");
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
    for (int i = 15; i < 37; i++) {
        for (int k = 118; k < 174; k++) {
            attron(COLOR_PAIR(7));
            mvprintw(i, k, " ");
            attroff(COLOR_PAIR(7));
        }
    }
}
