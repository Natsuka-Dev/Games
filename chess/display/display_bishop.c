#include <ncursesw/curses.h>

#include "../all.h"

void display_bishop_info(t_game *game) {
    int row = game->selected.row;
    int col = game->selected.col;
    if (row < 0 || col < 0 || !(game->board[row][col].type == BISHOP)) // nothing selected
        return ;
}
