#include <ncursesw/curses.h>

#include "../all.h"

void move_all_pieces(t_game *game, wint_t key) {
    if (key != ' ')
        return ;
    move_pawn(game);
    // move bishop etc
    // move king etc
}
