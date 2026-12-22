#include <ncursesw/curses.h>

#include "../all.h"

#define ROWS 5
#define COLS 13

void move_cursor(t_game *game, wint_t key) {
    t_pos *pos = &game->cursor;

    if (key == KEY_RIGHT && pos->col < 7)
        pos->col += 1;
    else if (key == KEY_LEFT && pos->col)
        pos->col -= 1;
    else if (key == KEY_UP && pos->row)
        pos->row -= 1;
    else if (key == KEY_DOWN && pos->row < 7)
        pos->row += 1;
    for (int z = 0; z < 4; z++) {
        int color = 3 + (!((pos->col + pos->row) & 1));
        if (game->cursor.row == game->selected.row && game->cursor.col == game->selected.col)
            color += 2;
        attron(COLOR_PAIR(color));
        mvaddnwstr(pos->row * ROWS + (z / 2) * (ROWS - 1),
                   pos->col * COLS + (z % 2) * (COLS - 1) + 7, CURSOR[z], 1);
        attroff(COLOR_PAIR(color));
    }
}

void move_promotion_cursor(wint_t key, int *limit) {
    if (key == KEY_RIGHT && *limit < 3)
        *limit += 1;
    else if (key == KEY_LEFT && *limit > 0)
        *limit -= 1;
    for (int i = 0; i < 4; i++) {
        attron(COLOR_PAIR(15));
        // mvaddnwstr(38 + ((i )) ? 5 : 0), (119 + *limit + 13 * *limit), CURSOR[i], 1);

        mvaddnwstr(38 + (i / 2) * (ROWS - 1),
            119 + (i % 2) * (COLS - 1) +  *limit * 13 + *limit, CURSOR[i], 1);
        attroff(COLOR_PAIR(15));
    }
    mvprintw(30, 130, "%d", *limit);
}
