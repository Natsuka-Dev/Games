#include <ncursesw/curses.h>

#include "../all.h"

void selected(t_game *game, wint_t key) {
    t_pos *cur = &game->cursor;
    t_pos *selected = &game->selected;

    if (key != ' ')
        return;
    if (game->turn == game->board[game->cursor.row][game->cursor.col].color && game->board[cur->row][cur->col].type && (cur->col != selected->col || cur->row != selected->row)) // select
        game->selected = *cur;
    // else if (cur->row == selected->row && cur->col == selected->col) { // same box -> unselect
    //     *selected = (t_pos){-1, -1};
    //     return;
    // }
    // clic a coté -> unselect
}
