#include "../all.h"

static void update_game_info(t_game *game) {
    game->board[game->cursor.row][game->cursor.col].color = game->turn;
    game->board[game->cursor.row][game->cursor.col].type = KING;
    game->board[game->selected.row][game->selected.col].type = 0;
    if (game->selected.col == 4) {
        if (game->selected.row == 7) {
            game->castling.white_short_castling = false;
            game->castling.white_long_castling = false;
        }
        if (!game->selected.row) {
            game->castling.black_short_castling = false;
            game->castling.black_long_castling = false;
        }
    }
    game->selected = (t_pos){-1, -1};
    game->en_passant = (t_pos){-1, -1};
    game->turn = (game->turn) ? 0 : 1;
    game->moves++;
    cancel_castling(game);
}

void move_king(t_game *game) {
    int row = game->selected.row;
    int col = game->selected.col;

    if (row < 0 || col < 0 || !(game->board[row][col].type == KING)) // nothing selected
    return ;
    if (game->selected.row + 1 < 8 && game->selected.row + 1 == game->cursor.row && game->selected.col == game->cursor.col && (!game->board[game->cursor.row][game->cursor.col].type || game->board[row + 1][col].color != game->turn)) {
        update_game_info(game);
        return ;
    }
    if (game->selected.row - 1 >= 0 && game->selected.row - 1 == game->cursor.row && game->selected.col == game->cursor.col && (!game->board[game->cursor.row][game->cursor.col].type || game->board[row - 1][col].color != game->turn)) {
        update_game_info(game);
        return ;
    }
    if (game->selected.col + 1 < 8 && game->selected.col + 1 == game->cursor.col && game->selected.row == game->cursor.row && (!game->board[game->cursor.row][game->cursor.col].type || game->board[row][col + 1].color != game->turn)) {
        update_game_info(game);
        return ;
    }
    if (game->selected.col - 1 >= 0 && game->selected.col - 1 == game->cursor.col && game->selected.row == game->cursor.row && (!game->board[game->cursor.row][game->cursor.col].type || game->board[row][col - 1].color != game->turn)) {
        update_game_info(game);
        return ;
    }
    if (game->selected.row + 1 < 8 && game->selected.col + 1 < 8 && game->selected.row + 1 == game->cursor.row && game->selected.col + 1 == game->cursor.col && (!game->board[game->cursor.row][game->cursor.col].type || game->board[row + 1][col + 1].color != game->turn)) {
        update_game_info(game);
        return ;
    }
    if (game->selected.row - 1 >= 0 && game->selected.col - 1 >= 0 && game->selected.row - 1 == game->cursor.row && game->selected.col - 1 == game->cursor.col && (!game->board[game->cursor.row][game->cursor.col].type || game->board[row - 1][col - 1].color != game->turn)) {
        update_game_info(game);
        return ;
    }
    if (game->selected.row - 1 >= 0 && game->selected.col + 1 < 8 && game->selected.row - 1 == game->cursor.row && game->selected.col + 1 == game->cursor.col && (!game->board[game->cursor.row][game->cursor.col].type || game->board[row - 1][col + 1].color != game->turn)) {
        update_game_info(game);
        return ;
    }
    if (game->selected.row + 1 < 8 && game->selected.col - 1 >= 0 && game->selected.row + 1 == game->cursor.row && game->selected.col - 1 == game->cursor.col && (!game->board[game->cursor.row][game->cursor.col].type || game->board[row + 1][col - 1].color != game->turn)) {
        update_game_info(game);
        return ;
    }
}
