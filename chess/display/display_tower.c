#include <ncursesw/curses.h>

#include "../all.h"

void display_rook_info(t_game *game) {
    int row = game->selected.row;
    int col = game->selected.col;
    if (row < 0 || col < 0 || !(game->board[row][col].type == ROOK)) // nothing selected
    return ;
    for (int i = 1; i < 8; i++) { // going down
        if (game->selected.row + i > 7 || (game->board[game->selected.row + i][game->selected.col].type && game->board[game->selected.row + i][game->selected.col].color == game->turn))
            break ;
        if (game->board[game->selected.row + i][game->selected.col].type && game->board[game->selected.row + i][game->selected.col].color != game->turn) {
            for (int k = 0; k < 4; k++) {
                attron(COLOR_PAIR(12 + !((game->selected.row + i + game->selected.col) & 1)));
                mvaddwstr(((game->selected.row + i) * 5 + ((k > 1) ? 4 : 0)), (game->selected.col) * 13 + 7 + ((k & 1) ? 12 : 0), IN_DANGER[k]);
                attroff(COLOR_PAIR(12 + !((game->selected.row + i + game->selected.col) & 1)));
            }
            break ;
        }
        attron(COLOR_PAIR(12 + !((row + col + i) & 1)));
        mvaddnwstr((row + i) * 5 + 2, col * 13 + 7 + 6, CIRCLE, 1);
        attroff(COLOR_PAIR(12 + !((row + col + i) & 1)));
    }
    for (int i = 1; i < 8; i++) { // going up
        if (game->selected.row - i < 0 || (game->board[game->selected.row - i][game->selected.col].type && game->board[game->selected.row - i][game->selected.col].color == game->turn))
            break ;
        if (game->board[game->selected.row - i][game->selected.col].type && game->board[game->selected.row - i][game->selected.col].color != game->turn) {
            for (int k = 0; k < 4; k++) {
                attron(COLOR_PAIR(12 + !((game->selected.row - i + game->selected.col) & 1)));
                mvaddwstr(((game->selected.row - i) * 5 + ((k > 1) ? 4 : 0)), (game->selected.col) * 13 + 7 + ((k & 1) ? 12 : 0), IN_DANGER[k]);
                attroff(COLOR_PAIR(12 + !((game->selected.row - i + game->selected.col) & 1)));
            }
            break ;
        }
        attron(COLOR_PAIR(12 + !((row + col - i) & 1)));
        mvaddnwstr((row - i) * 5 + 2, col * 13 + 7 + 6, CIRCLE, 1);
        attroff(COLOR_PAIR(12 + !((row + col - i) & 1)));
    }
    for (int i = 1; i < 8; i++) { // going right
        if (game->selected.col + i > 7 || (game->board[game->selected.row][game->selected.col + i].type && game->board[game->selected.row][game->selected.col + i].color == game->turn))
            break ;
        if (game->board[game->selected.row][game->selected.col + i].type && game->board[game->selected.row][game->selected.col + i].color != game->turn) {
            for (int k = 0; k < 4; k++) {
                attron(COLOR_PAIR(12 + !((game->selected.row + i + game->selected.col) & 1)));
                mvaddwstr(((game->selected.row) * 5 + ((k > 1) ? 4 : 0)), (game->selected.col + i) * 13 + 7 + ((k & 1) ? 12 : 0), IN_DANGER[k]);
                attroff(COLOR_PAIR(12 + !((game->selected.row + i + game->selected.col) & 1)));
            }
            break ;
        }
        attron(COLOR_PAIR(12 + !((row + col + i) & 1)));
        mvaddnwstr(row * 5 + 2, (col - i) * 13 + 7 + 6, CIRCLE, 1);
        attroff(COLOR_PAIR(12 + !((row + col + i) & 1)));
    }
    for (int i = 1; i < 8; i++) { // going left
        if (game->selected.col - i < 0 || (game->board[game->selected.row][game->selected.col - i].type && game->board[game->selected.row][game->selected.col - i].color == game->turn))
            break ;
        if (game->board[game->selected.row][game->selected.col - i].type && game->board[game->selected.row][game->selected.col - i].color != game->turn) {
            for (int k = 0; k < 4; k++) {
                attron(COLOR_PAIR(12 + !((game->selected.row - i + game->selected.col) & 1)));
                mvaddwstr(((game->selected.row) * 5 + ((k > 1) ? 4 : 0)), (game->selected.col - i) * 13 + 7 + ((k & 1) ? 12 : 0), IN_DANGER[k]);
                attroff(COLOR_PAIR(12 + !((game->selected.row - i + game->selected.col) & 1)));
            }
            break ;
        }
        attron(COLOR_PAIR(12 + !((row + col - i) & 1)));
        mvaddnwstr(row * 5 + 2, (col - i) * 13 + 7 + 6, CIRCLE, 1);
        attroff(COLOR_PAIR(12 + !((row + col - i) & 1)));
    }
}
