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
                int pair = (!(count & 1)) + 1;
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

void display_pawn_circles(t_game *game) { // pion
    int row = game->selected.row;
    int col = game->selected.col;
    int color = (game->board[row][col].color == C_WHITE) ? -1 : 1;

    if (row < 0 || col < 0 || !(game->board[row][col].type == PAWN)) // nothing selected
        return ;
    if (game->selected.col > -1) { // PAWN
        if (!(game->board[row + 1 - ((game->turn == C_BLACK) ? 0 : 2)][col].type)) { // is the next box free
            for (int z = 0; z < 3; z++) {
                attron(COLOR_PAIR(12 + ((row + col) & 1)));
                mvaddwstr((row + color) * 5 + 1 + z, col * 13 + 10, SMALL_SQUARE[z]);
                attroff(COLOR_PAIR(12 + ((row + col) & 1)));
            }
            if ((game->selected.row == (6 - ((color == 1) ? 5 : 0))) && !(game->board[row + 2 - ((color == 1) ? 0 : 4)][col].type)) { // Did the pawn move + is the box2 free
                for (int w = 0; w < 3; w++) {
                    attron(COLOR_PAIR(12 + !((row + col) & 1)));
                    mvaddwstr((row + color) * 5 + 6 - ((color == -1)? 10 : 0) + w, col * 13 + 10, SMALL_SQUARE[w]);
                    attroff(COLOR_PAIR(12 + !((row + col) & 1)));
                }
            }
        }
    }
    if (game->selected.col - 1 > 0 && game->board[game->selected.row + color][game->selected.col - 1].type && game->board[game->selected.row + color][game->selected.col - 1].color != game->turn) { // Can the pawn eat another piece (to the left)
        attron(COLOR_PAIR(12 + !((game->selected.row + game->selected.col) & 1)));
        mvaddwstr((game->selected.row + color) * 5 + 0, (game->selected.col - 1) * 13 + 7 + 0, IN_DANGER[0]);
        mvaddwstr((game->selected.row + color) * 5 + 0, (game->selected.col - 1) * 13 + 7 + 11, IN_DANGER[1]);
        mvaddwstr((game->selected.row + color) * 5 + 1, (game->selected.col - 1) * 13 + 7 + 0, IN_DANGER[2]);
        mvaddwstr((game->selected.row + color) * 5 + 1, (game->selected.col - 1) * 13 + 7 + 12, IN_DANGER[3]);
        mvaddwstr((game->selected.row + color) * 5 + 3, (game->selected.col - 1) * 13 + 7 + 0, IN_DANGER[4]);
        mvaddwstr((game->selected.row + color) * 5 + 3, (game->selected.col - 1) * 13 + 7 + 12, IN_DANGER[5]);
        mvaddwstr((game->selected.row + color) * 5 + 4, (game->selected.col - 1) * 13 + 7 + 0, IN_DANGER[6]);
        mvaddwstr((game->selected.row + color) * 5 + 4, (game->selected.col - 1) * 13 + 7 + 11, IN_DANGER[7]);
        attroff(COLOR_PAIR(12 + !((game->selected.row + game->selected.col) & 1)));
    }
    if (game->selected.col + 1 < 8 && game->board[game->selected.row + color][game->selected.col + 1].type && game->board[game->selected.row + color][game->selected.col + 1].color != game->turn) { // Can the pawn eat another piece (to the right)
        attron(COLOR_PAIR(12 + !((game->selected.row + game->selected.col) & 1)));
        mvaddwstr((game->selected.row + color) * 5 + 0, (game->selected.col + 1) * 13 + 7 + 0, IN_DANGER[0]);
        mvaddwstr((game->selected.row + color) * 5 + 0, (game->selected.col + 1) * 13 + 7 + 11, IN_DANGER[1]);
        mvaddwstr((game->selected.row + color) * 5 + 1, (game->selected.col + 1) * 13 + 7 + 0, IN_DANGER[2]);
        mvaddwstr((game->selected.row + color) * 5 + 1, (game->selected.col + 1) * 13 + 7 + 12, IN_DANGER[3]);
        mvaddwstr((game->selected.row + color) * 5 + 3, (game->selected.col + 1) * 13 + 7 + 0, IN_DANGER[4]);
        mvaddwstr((game->selected.row + color) * 5 + 3, (game->selected.col + 1) * 13 + 7 + 12, IN_DANGER[5]);
        mvaddwstr((game->selected.row + color) * 5 + 4, (game->selected.col + 1) * 13 + 7 + 0, IN_DANGER[6]);
        mvaddwstr((game->selected.row + color) * 5 + 4, (game->selected.col + 1) * 13 + 7 + 11, IN_DANGER[7]);
        attroff(COLOR_PAIR(12 + !((game->selected.row + game->selected.col) & 1)));
    }
}

void board_display(t_game *game, wint_t key) {
    selected(game, key);
    move_all_pieces(game, key);
    display_menu();
    display_pieces(game);
    display_pawn_circles(game);
    move_cursor(game, key);
    game_infos(game);
    refresh();
}
