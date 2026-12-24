#include "../all.h"

void move_all_pieces(t_game *game, wint_t key) {
    if (key != ' ')
        return ;
    move_pawn(game);
    move_rook(game);
    move_bishop(game);
    move_queen(game);
    move_knight(game);
    move_king(game);
    if (game->cursor.col != game->selected.col || game->cursor.row != game->selected.row)
        game->selected = (t_pos){-1, -1}; // unselect after the second click
}
