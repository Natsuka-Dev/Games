#include <ncursesw/curses.h>

#include "../all.h"

void display_bishop_info(t_game *game) {
    int         row = game->selected.row;
    int         col = game->selected.col;
    const int   sign[2] = {1, -1};

    if (row < 0 || col < 0 || !(game->board[row][col].type == BISHOP)) // nothing selected
        return ;
    attron(COLOR_PAIR(12 + !((row + col) & 1)));
    for (int a = 0; a < 2; a++) {
        for (int b = 0; b < 2; b++) {
            for (int i = 1; i < 8; i++) { // diagonals
                t_game copy = *game;
                if (game->selected.row + sign[a] * i > 7 || game->selected.row + sign[a] * i < 0 || game->selected.col + sign[b] * i > 7 || game->selected.col + sign[b] * i < 0 || (game->board[game->selected.row + sign[a] * i][game->selected.col + sign[b] * i].type && game->board[game->selected.row + sign[a] * i][game->selected.col + sign[b] * i].color == game->turn))
                    break ;
                copy.board[row + sign[a] * i][col + sign[b] * i].color = (game->turn == C_WHITE) ? C_WHITE : C_BLACK;
                copy.board[row + sign[a] * i][col + sign[b] * i].type = BISHOP;
                copy.board[row][col].type = NONE;
                if (!is_check(&copy, (game->turn == C_WHITE) ? C_WHITE : C_BLACK, (t_pos){-1, -1}) && !game->board[game->selected.row + sign[a] * i][game->selected.col + sign[b] * i].type)
                    mvaddnwstr((row + sign[a] * i) * 5 + 5, (col + sign[b] * i) * 13 + 7 + 6, CIRCLE, 1);
                else if (!is_check(&copy, (game->turn == C_WHITE) ? C_WHITE : C_BLACK, (t_pos){-1, -1}) && game->board[game->selected.row + sign[a] * i][game->selected.col + sign[b] * i].type) {
                    for (int k = 0; k < 5; k++)
                        mvchgat((game->selected.row + sign[a] * i) * 5 + k + 3, (game->selected.col + sign[b] * i) * 13 + 7, 13, A_BOLD, 17 - (((game->selected.row + sign[a] * i) + (game->selected.col + sign[b] * i)) & 1), NULL);
                    break ;
                }
            }
        }
    }
    attroff(COLOR_PAIR(12 + !((row + col) & 1)));
}
