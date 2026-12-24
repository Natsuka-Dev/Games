#include <ncursesw/curses.h>
#include <string.h>

#include "../all.h"

void display_menu(t_game *game) {
    char *pieces[7] = { "NONE", "PAWN", "KNIGHT", "BISHOP", "ROOK", "QUEEN", "KING" };
    char *color[2] = { "WHITE", "BLACK" };

    attron(COLOR_PAIR(7));
    for (int p = 3; p < 43; p++) { /* Digits (left side) */
        mvaddwstr(p, 0, DIGITS[p - 3]);
    }
    for (int q = 0; q < 3; q++) { /* Letters (bottom) */
        mvaddwstr(q + 43, 0, LETTERS[q]);
    }
    for (int i = 0; i < 3; i++) { /* Black top line */
        for (int k = 0; k < 111; k++)
            mvprintw(i, k, " ");
    }
    for (int h = 0; h < 3; h++) { /* EPICHESS */
        mvaddwstr(0 + h, 35, TITLE[h]);
    }
    for (int i = 0; i < 46; i++) { /* Right line */
        for (int k = 111; k < 118; k++)
            mvprintw(i, k, " ");
    }
    attroff(COLOR_PAIR(7));
    attron(COLOR_PAIR(20));
    for (int i = 118; i < 181; i++) { /* Top timer */
        for (int k = 0; k < 3; k++)
            mvprintw(k, i, " ");
    }
    mvprintw(1, 135, "Here will be my future timer");
    attroff(COLOR_PAIR(20));
    attron(COLOR_PAIR(8));
    for (int i = 118; i < 181; i++) { /* Bottom timer */
        for (int k = 43; k < 46; k++)
            mvprintw(k, i, " ");
    }
    mvprintw(44, 135, "Here will be my future timer");
    attroff(COLOR_PAIR(8));
    attron(COLOR_PAIR(9));
    for (int i = 118; i < 181; i++) { /* Background */
        for (int k = 3; k < 43; k++)
            mvprintw(k, i, " ");
    }
    for (int i = 118; i < 181; i++) { /* Background */
        for (int k = 42; k < 43; k++)
            mvprintw(k, i, " ");
    }
    mvprintw(4, 119, "  CURSOR         SELECTED         PIECE         INFOS");
    mvprintw(6, 118, "  row -> %d        row -> %d", game->cursor.row, game->selected.row);
    mvprintw(7, 118, "  col -> %d        col -> %d", game->cursor.col, game->selected.col);
    mvprintw(6, 149, "  Type: %s", pieces[game->board[game->cursor.row][game->cursor.col].type]);
    mvprintw(7, 149, "  Color: %s", (!game->board[game->cursor.row][game->cursor.col].type) ? "NONE" : color[game->board[game->cursor.row][game->cursor.col].color]);
    mvprintw(6, 165, "  Moves: %d", game->moves);
    mvprintw(7, 165, "  Turn: %s", game->turn == C_WHITE ? "WHITE" : "BLACK");
    mvprintw(9, 119, "  CASTLING");
    mvprintw(10, 118, "  Short White -> %d", game->castling.white_short_castling);
    mvprintw(11, 118, "  Long White -> %d", game->castling.white_long_castling);
    mvprintw(12, 118, "  Short Black -> %d", game->castling.black_short_castling);
    mvprintw(13, 118, "  Long Black -> %d", game->castling.black_long_castling);
    mvprintw(9, 145, "  STATUS");
    mvprintw(10, 145, "  %s", ((game->status == ONGOING) ? "ONGOING" : (game->status == CHECK) ? "CHECK" : "CHECKMATE"));
    
    attroff(COLOR_PAIR(9));
}

/*
for (int z = 0; z < 5; z++) {
    mvaddnwstr(38 + z, 119 + (0 * 13) + 0, drawings[game->board[row][col].color][QUEEN][z], 13);
    mvaddnwstr(38 + z, 119 + (1 * 13) + 1, drawings[game->board[row][col].color][ROOK][z], 13);
    mvaddnwstr(38 + z, 119 + (2 * 13) + 2, drawings[game->board[row][col].color][BISHOP][z], 13);
    mvaddnwstr(38 + z, 119 + (3 * 13) + 3, drawings[game->board[row][col].color][KNIGHT][z], 13);
*/