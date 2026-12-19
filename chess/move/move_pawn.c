#include <ncursesw/curses.h>

#include "../all.h"

void move_pawn_forward(t_game *game, wint_t key, int row, int col) {
    t_pos source = {row, col};
    int color = (game->board[row][col].color == 1) ? 1 : -1; // -1 == white && 1 == black

    if (game->cursor.col == col && ((color == 1) ? 1 : 6) == col && game->cursor.row == (row + 2)) { // possibility to double "move" forward
        t_pos destination = {row, col};
        move_piece(game, key, source, destination, PAWN);
    }
    // Move if x + 1
}

// void eat_with_pawn(t_game *game) {

// }

// void promotion(t_game *game) {

// }

void move_pawn(t_game *game, wint_t key) {
    int row = game->selected.row;
    int col = game->selected.col;

    if (!game->selected.col || game->board[row][col].type != PAWN)
        return ;
    move_pawn_forward(game, key, row, col);
    // eat_with_pawn(game);
    // promotion(game);
}