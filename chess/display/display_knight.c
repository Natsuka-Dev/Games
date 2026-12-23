#include <ncursesw/curses.h>

#include "../all.h"

void display_knight_info(t_game *game) {
    int row = game->selected.row;
    int col = game->selected.col;
    const int forward[8] = {2, -2, 0, 0, 2, -2, 0, 0};
    const int sign[8] = {0, 0, 1, -1, 0, 0, -1, 1};

    if (row < 0 || col < 0 || !(game->board[row][col].type == KNIGHT)) // nothing selected
        return ;
    attron(COLOR_PAIR(12 + ((row + col) & 1)));
    for (int a = 0; a < 8; a++) {
        if ((game->selected.row + (forward[a] + sign[a])) > 7 || (game->selected.col + forward[7 - a] + sign[7 - a]) > 7 || (game->selected.col + (forward[7 - a] + sign[7 - a])) < 0 || (game->selected.row + forward[a] + sign[a]) < 0 || (game->board[game->selected.row + (forward[a] + sign[a])][(game->selected.col + (forward[7 - a] + sign[7 - a]))].type && game->board[game->selected.row + (forward[a] + sign[a])][(game->selected.col + (forward[7 - a] + sign[7 - a]))].color == game->turn))
            continue ;
        else if (game->board[game->selected.row + forward[a] + sign[a]][game->selected.col + forward[7 - a] + sign[7 - a]].type && game->board[game->selected.row + forward[a] + sign[a]][game->selected.col + forward[7 - a] + sign[7 - a]].color != game->turn) {
            for (int k = 0; k < 4; k++)
                mvaddwstr(((game->selected.row + forward[a] + sign[a]) * 5 + ((k > 1) ? 4 : 0)), (game->selected.col + forward[7 - a] + sign[7 - a]) * 13 + 7 + ((k & 1) ? 12 : 0), IN_DANGER[k]);
            continue ;
        }
        else {
            mvaddnwstr((row + forward[a] + sign[a]) * 5 + 2, (col + forward[7 - a] + sign[7 - a]) * 13 + 7 + 6, CIRCLE, 1);
            continue ;
        }
    }
    attroff(COLOR_PAIR(12 + ((row + col) & 1)));
}
