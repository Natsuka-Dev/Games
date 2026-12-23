#include <ncursesw/curses.h>
#include <string.h>

#include "../all.h"

void game_infos(t_game *game) {
    char *pieces[7] = { "NONE", "PAWN", "KNIGHT", "BISHOP", "ROOK", "QUEEN", "KING" };
    char *color[3] = { "WHITE", "BLACK" };
    mvprintw(9, 119, "CURSOR         SELECTED");
    mvprintw(11, 118, "row -> %d        row -> %d", game->cursor.row, game->selected.row);
    mvprintw(12, 118, "col -> %d        col -> %d", game->cursor.col, game->selected.col);
    mvprintw(9, 152, "PIECE          INFOS");
    mvprintw(11, 149, "Type: %s", pieces[game->board[game->cursor.row][game->cursor.col].type]);
    mvprintw(12, 149, "Color: %s", !strcmp((pieces[game->board[game->cursor.row][game->cursor.col].type]), "NONE") ? "NONE" : color[game->board[game->cursor.row][game->cursor.col].color]);
    mvprintw(11, 165, "Moves: %d", game->moves);
    mvprintw(12, 165, "Turn: %s", game->turn == 0 ? "WHITE" : "BLACK");
}

void display_menu(t_game *game) {
    attron(COLOR_PAIR(7));
    for (int p = 0; p < 40; p++) { /* Digits (left side) */
        mvaddwstr(p, 0, DIGITS[p]);
    }
    for (int q = 0; q < 3; q++) { /* Letters (bottom) */
        mvaddwstr(q + 40, 0, LETTERS[q]);
    }
    for (int h = 0; h < 3; h++) { /* EPICHESS */
        mvaddwstr(4 + h, 123, TITLE[h]);
    }
    for (int i = 15; i < 37; i++) { /* Blackboard */
        for (int k = 118; k < 174; k++)
            mvprintw(i, k, " ");
    }
    mvprintw(15, 120, "%d.", game->moves / 2 + 1); // afficher le board des moves
    attroff(COLOR_PAIR(7));
}
