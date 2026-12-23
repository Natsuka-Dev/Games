#include <ncursesw/curses.h>

#include "../all.h"

void display_bishop_info(t_game *game) {
    int row = game->selected.row;
    int col = game->selected.col;
    const int sign[2] = {1, -1};

    if (row < 0 || col < 0 || !(game->board[row][col].type == BISHOP)) // nothing selected
        return ;
    attron(COLOR_PAIR(12 + !((row + col) & 1)));
    for (int a = 0; a < 2; a++) {
        for (int b = 0; b < 2; b++) {
            for (int i = 1; i < 8; i++) { // diagonals
                if (game->selected.row + sign[a] * i > 7 || game->selected.row + sign[a] * i < 0 || game->selected.col + sign[b] * i > 7 || game->selected.col + sign[b] * i < 0 || (game->board[game->selected.row + sign[a] * i][game->selected.col + sign[b] * i].type && game->board[game->selected.row + sign[a] * i][game->selected.col + sign[b] * i].color == game->turn))
                    break ;
                if (!game->board[game->selected.row + sign[a] * i][game->selected.col + sign[b] * i].type)
                    mvaddnwstr((row + sign[a] * i) * 5 + 2, (col + sign[b] * i) * 13 + 7 + 6, CIRCLE, 1);
                else if (game->board[game->selected.row + sign[a] * i][game->selected.col + sign[b] * i].type) {
                    for (int k = 0; k < 5; k++) // tint the whole square, the piece drawing stays
                        mvchgat((game->selected.row + sign[a] * i) * 5 + k, (game->selected.col + sign[b] * i) * 13 + 7, 13, A_BOLD, 17 - (((game->selected.row + sign[a] * i) + (game->selected.col + sign[b] * i)) & 1), NULL);
                    break ;
                }
            }            
        }
    }
    attroff(COLOR_PAIR(12 + !((row + col) & 1)));
    }
