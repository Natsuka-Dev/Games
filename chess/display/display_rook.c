#include <ncursesw/curses.h>

#include "../all.h"

void display_rook_info(t_game *game) {
    int row = game->selected.row;
    int col = game->selected.col;

    if (row < 0 || col < 0 || !(game->board[row][col].type == ROOK)) // nothing selected
        return ;
    for (int i = 1; i < 8; i++) { // going down
        attron(COLOR_PAIR(12 + !((row + col + i) & 1)));
        if (game->selected.row + i > 7 || (game->board[game->selected.row + i][game->selected.col].type && game->board[game->selected.row + i][game->selected.col].color == game->turn))
            break ;
        if (game->board[game->selected.row + i][game->selected.col].type && game->board[game->selected.row + i][game->selected.col].color != game->turn) {
            for (int k = 0; k < 5; k++) {
                mvchgat((game->selected.row + i) * 5 + k, (game->selected.col) * 13 + 7, 13, A_BOLD, 17 - (((game->selected.row + i) + (game->selected.col)) & 1), NULL);
            }
            break ;
        }
        mvaddnwstr((row + i) * 5 + 2, col * 13 + 7 + 6, CIRCLE, 1);
        attroff(COLOR_PAIR(12 + !((row + col + i) & 1)));
    }
    for (int i = 1; i < 8; i++) { // going up
        attron(COLOR_PAIR(12 + !((row + col + i) & 1)));
        if (game->selected.row - i < 0 || (game->board[game->selected.row - i][game->selected.col].type && game->board[game->selected.row - i][game->selected.col].color == game->turn))
            break ;
        if (game->board[game->selected.row - i][game->selected.col].type && game->board[game->selected.row - i][game->selected.col].color != game->turn) {
            for (int k = 0; k < 5; k++) { // tint the whole square, the piece drawing stays
                mvchgat((game->selected.row - i) * 5 + k, (game->selected.col) * 13 + 7, 13, A_BOLD, 17 - (((game->selected.row - i) + (game->selected.col)) & 1), NULL);
            }
            break ;
        }
        mvaddnwstr((row - i) * 5 + 2, col * 13 + 7 + 6, CIRCLE, 1);
        attroff(COLOR_PAIR(12 + !((row + col + i) & 1)));
    }
    for (int i = 1; i < 8; i++) { // going right
        attron(COLOR_PAIR(12 + !((row + col + i) & 1)));
        if (game->selected.col + i > 7 || (game->board[game->selected.row][game->selected.col + i].type && game->board[game->selected.row][game->selected.col + i].color == game->turn))
            break ;
        if (game->board[game->selected.row][game->selected.col + i].type && game->board[game->selected.row][game->selected.col + i].color != game->turn) {
            for (int k = 0; k < 5; k++) { // tint the whole square, the piece drawing stays
                mvchgat((game->selected.row) * 5 + k, (game->selected.col + i) * 13 + 7, 13, A_BOLD, 17 - (((game->selected.row) + (game->selected.col + i)) & 1), NULL);
            }
            break ;
        }
        mvaddnwstr(row * 5 + 2, (col + i) * 13 + 7 + 6, CIRCLE, 1);
        attroff(COLOR_PAIR(12 + !((row + col + i) & 1)));
    }
    for (int i = 1; i < 8; i++) { // going left
        attron(COLOR_PAIR(12 + !((row + col + i) & 1)));
        if (game->selected.col - i < 0 || (game->board[game->selected.row][game->selected.col - i].type && game->board[game->selected.row][game->selected.col - i].color == game->turn))
            break ;
        if (game->board[game->selected.row][game->selected.col - i].type && game->board[game->selected.row][game->selected.col - i].color != game->turn) {
            for (int k = 0; k < 5; k++) { // tint the whole square, the piece drawing stays
                mvchgat((game->selected.row) * 5 + k, (game->selected.col - i) * 13 + 7, 13, A_BOLD, 17 - (((game->selected.row) + (game->selected.col - i)) & 1), NULL);
            }
            break ;
        }
        mvaddnwstr(row * 5 + 2, (col - i) * 13 + 7 + 6, CIRCLE, 1);
        attroff(COLOR_PAIR(12 + !((row + col + i) & 1)));
    }
}
