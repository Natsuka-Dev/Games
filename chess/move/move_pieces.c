#include <ncursesw/curses.h>

#include "../all.h"

void move_all_pieces(t_game *game, wint_t key) {
    (void)key;
    move_pawn(game, key);
}

void move_piece(t_game *game, wint_t key, t_pos source, t_pos destination, t_piece piece) {
    int color = game->cursor.col + game->cursor.row;

    if (key != ' ')
        return ;
    for (int u = 0; u < 7; u++) {
        
    }
    for (int i = 0; i < 5; i++) {
        attron(COLOR_PAIR((color & 1) + 1) | A_BOLD);
        mvaddnwstr(destination.col, destination.row, game->board[source.row][source.col].type, 13);
        attroff(COLOR_PAIR((color & 1) + 1) | A_BOLD);
    }
}
