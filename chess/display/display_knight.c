#include <ncursesw/curses.h>

#include "../all.h"

int display_knight_info(t_game *game, t_pos pos) {
    int row = game->selected.row;
    int col = game->selected.col;
    const int forward[8] = {2, -2, 0, 0, 2, -2, 0, 0};
    const int sign[8] = {0, 0, 1, -1, 0, 0, -1, 1};
    int solutions = 0;

    if (pos.col >= 0) {
        row = pos.row;
        col = pos.col;
    }
    if (row < 0 || col < 0 || !(game->board[row][col].type == KNIGHT)) // nothing selected
    return (solutions);
    attron(COLOR_PAIR(12 + ((row + col) & 1)));
    for (int a = 0; a < 8; a++) {
        t_game copy = *game;
        if ((row + (forward[a] + sign[a])) > 7 || (col + forward[7 - a] + sign[7 - a]) > 7 || (col + (forward[7 - a] + sign[7 - a])) < 0 || (row + forward[a] + sign[a]) < 0 || (game->board[row + (forward[a] + sign[a])][(col + (forward[7 - a] + sign[7 - a]))].type && game->board[row + (forward[a] + sign[a])][(col + (forward[7 - a] + sign[7 - a]))].color == game->turn))
            continue ;
        copy.board[row + forward[a] + sign[a]][col + forward[7 - a] + sign[7 - a]].color = (game->turn == C_WHITE) ? C_WHITE : C_BLACK;
        copy.board[row + forward[a] + sign[a]][col + forward[7 - a] + sign[7 - a]].type = KNIGHT;
        copy.board[row][col].type = NONE;
        if (!is_check(&copy, (game->turn == C_WHITE) ? C_WHITE : C_BLACK, (t_pos){-1, -1}) && game->board[row + forward[a] + sign[a]][col + forward[7 - a] + sign[7 - a]].type && game->board[row + forward[a] + sign[a]][col + forward[7 - a] + sign[7 - a]].color != game->turn) {
            for (int k = 0; k < 5; k++)
                mvchgat((row + forward[a] + sign[a]) * 5 + k + 3, (col + forward[7 - a] + sign[7 - a]) * 13 + 7, 13, A_BOLD, 17 - (((row + forward[a] + sign[a]) + (col + forward[7 - a] + sign[7 - a])) & 1), NULL);
            solutions++;
            continue ;
        }
        else if (!is_check(&copy, (game->turn == C_WHITE) ? C_WHITE : C_BLACK, (t_pos){-1, -1})) {
            solutions++;
            mvaddnwstr((row + forward[a] + sign[a]) * 5 + 5, (col + forward[7 - a] + sign[7 - a]) * 13 + 7 + 6, CIRCLE, 1);
            continue ;
        }
    }
    attroff(COLOR_PAIR(12 + ((row + col) & 1)));
    return (solutions);
}
