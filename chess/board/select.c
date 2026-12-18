#include <ncursesw/curses.h>

#include "../all.h"

void selected(t_game *game, wint_t key) {
    int x = game->cursor.row;
    int y = game->cursor.col;
    if (key == ' ' && game->board[game->cursor.row][game->cursor.col].type) {
        game->selected.row = x;
        game->selected.col = y;
        int box = game->selected.row + game->selected.col;
        for (int p = 0; p < 5; p++) {
            attron(COLOR_PAIR(10 + (box & 1)));
            mvaddnwstr(5 * x + p, 7 + 13 * y, drawings[game->board[x][y].color][game->board[x][y].type][p],13);
            attroff(COLOR_PAIR(10 + (box & 1)));
        }
    }
}
