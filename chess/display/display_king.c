#include <ncursesw/curses.h>

#include "../all.h"

void display_king_info(t_game *game) {
    int row = game->selected.row;
    int col = game->selected.col;

    if (row < 0 || col < 0 || !(game->board[row][col].type == KING)) // nothing selected
        return ;
    attron(COLOR_PAIR(12 + ((row + col) & 1)));
    if (game->selected.row + 1 < 8) {
        if (!game->board[game->selected.row + 1][game->selected.col].type)
            mvaddnwstr((row + 1) * 5 + 5, (col) * 13 + 7 + 6, CIRCLE, 1);
        else if (game->board[game->selected.row + 1][game->selected.col].type && game->board[game->selected.row + 1][game->selected.col].color != game->turn) {
            for (int k = 0; k < 5; k++) {
                mvchgat((game->selected.row + 1) * 5 + k + 3, (game->selected.col) * 13 + 7, 13, A_BOLD, 17 - (((game->selected.row + 1) + (game->selected.col)) & 1), NULL);
            }
        }
    }
    if (game->selected.row - 1 >= 0) {
        if (!game->board[game->selected.row - 1][game->selected.col].type)
            mvaddnwstr((row - 1) * 5 + 5, (col) * 13 + 7 + 6, CIRCLE, 1);
        else if (game->board[game->selected.row - 1][game->selected.col].type && game->board[game->selected.row - 1][game->selected.col].color != game->turn) {
            for (int k = 0; k < 5; k++) {
                mvchgat((game->selected.row - 1) * 5 + k + 3, (game->selected.col) * 13 + 7, 13, A_BOLD, 17 - (((game->selected.row - 1) + (game->selected.col)) & 1), NULL);
            }
        }
    }
    if (game->selected.col + 1 < 8){
        if (!game->board[game->selected.row][game->selected.col + 1].type)
            mvaddnwstr((row) * 5 + 5, (col + 1) * 13 + 7 + 6, CIRCLE, 1);
        else if (game->board[game->selected.row][game->selected.col + 1].type && game->board[game->selected.row][game->selected.col + 1].color != game->turn) {
            for (int k = 0; k < 5; k++) {
                mvchgat((game->selected.row) * 5 + k + 3, (game->selected.col + 1) * 13 + 7, 13, A_BOLD, 17 - (((game->selected.row) + (game->selected.col + 1)) & 1), NULL);
            }
        }
    }
    if (game->selected.col - 1 >= 0) {
        if (!game->board[game->selected.row][game->selected.col - 1].type)
            mvaddnwstr((row) * 5 + 5, (col - 1) * 13 + 7 + 6, CIRCLE, 1);
        else if (game->board[game->selected.row][game->selected.col - 1].type && game->board[game->selected.row][game->selected.col - 1].color != game->turn) {
            for (int k = 0; k < 5; k++) {
                mvchgat((game->selected.row) * 5 + k + 3, (game->selected.col - 1) * 13 + 7, 13, A_BOLD, 17 - (((game->selected.row) + (game->selected.col - 1)) & 1), NULL);
            }
        }
    }
    attron(COLOR_PAIR(12 + ((row + col) & 1)));
    attron(COLOR_PAIR(12 + !((row + col) & 1)));
    if (game->selected.row + 1 < 8 && game->selected.col + 1 < 8) {
        if (!game->board[game->selected.row + 1][game->selected.col + 1].type)
            mvaddnwstr((row + 1) * 5 + 5, (col + 1) * 13 + 7 + 6, CIRCLE, 1);
        else if (game->board[game->selected.row + 1][game->selected.col + 1].type && game->board[game->selected.row + 1][game->selected.col + 1].color != game->turn) {
            for (int k = 0; k < 5; k++) {
                mvchgat((game->selected.row + 1) * 5 + k + 3, (game->selected.col + 1) * 13 + 7, 13, A_BOLD, 17 - (((game->selected.row + 1) + (game->selected.col + 1)) & 1), NULL);
            }
        }
    }
    if (game->selected.row - 1 >= 0 && game->selected.col - 1 >= 0) {
        if (!game->board[game->selected.row - 1][game->selected.col - 1].type)
            mvaddnwstr((row - 1) * 5 + 5, (col - 1) * 13 + 7 + 6, CIRCLE, 1);
        else if (game->board[game->selected.row - 1][game->selected.col - 1].type && game->board[game->selected.row - 1][game->selected.col - 1].color != game->turn) {
            for (int k = 0; k < 5; k++) {
                mvchgat((game->selected.row - 1) * 5 + k + 3, (game->selected.col - 1) * 13 + 7, 13, A_BOLD, 17 - (((game->selected.row - 1) + (game->selected.col - 1)) & 1), NULL);
            }
        }
    }
    if (game->selected.row + 1 < 8 && game->selected.col - 1 >= 0) {
        if (!game->board[game->selected.row + 1][game->selected.col - 1].type)
            mvaddnwstr((row + 1) * 5 + 5, (col - 1) * 13 + 7 + 6, CIRCLE, 1);
        else if (game->board[game->selected.row + 1][game->selected.col - 1].type && game->board[game->selected.row + 1][game->selected.col - 1].color != game->turn) {
            for (int k = 0; k < 5; k++) {
                mvchgat((game->selected.row + 1) * 5 + k + 3, (game->selected.col - 1) * 13 + 7, 13, A_BOLD, 17 - (((game->selected.row + 1) + (game->selected.col - 1)) & 1), NULL);
            }
        }
    }
    if (game->selected.row - 1 >= 0 && game->selected.col + 1 < 8) {
        if (!game->board[game->selected.row - 1][game->selected.col + 1].type)
            mvaddnwstr((row - 1) * 5 + 5, (col + 1) * 13 + 7 + 6, CIRCLE, 1);
        else if (game->board[game->selected.row - 1][game->selected.col + 1].type && game->board[game->selected.row - 1][game->selected.col + 1].color != game->turn) {
            for (int k = 0; k < 5; k++) {
                mvchgat((game->selected.row - 1) * 5 + k + 3, (game->selected.col + 1) * 13 + 7, 13, A_BOLD, 17 - (((game->selected.row - 1) + (game->selected.col + 1)) & 1), NULL);
            }
        }
    }
    attroff(COLOR_PAIR(12 + !((row + col) & 1)));
}
