#include "../all.h"

static void update_game_info(t_game *game) {
    if (game->selected.row == 7 && !game->selected.col)
        game->castling.white_long_castling = false;
    if (game->selected.row == 7 && game->selected.col == 7)
        game->castling.white_short_castling = false;
    if (game->selected.row == 0 && !game->selected.col)
        game->castling.black_long_castling = false;
    if (game->selected.row == 0 && game->selected.col == 7)
        game->castling.black_short_castling = false;
    if (game->selected.row == 7) {
        if (game->selected.col == 7)
            game->castling.white_short_castling = false;
        if (!game->selected.col)
            game->castling.white_long_castling = false;
    }
    if (!game->selected.row) {
        if (game->selected.col == 7)
            game->castling.black_short_castling = false;
        if (!game->selected.col)
            game->castling.black_long_castling = false;
    }
    game->board[game->cursor.row][game->cursor.col].color = game->turn;
    game->board[game->cursor.row][game->cursor.col].type = ROOK;
    game->board[game->selected.row][game->selected.col].type = 0;
    game->selected = (t_pos){-1, -1};
    game->en_passant = (t_pos){-1, -1};
    game->turn = (game->turn) ? 0 : 1;
    game->moves++;
}

void move_rook(t_game *game) {
    int row = game->selected.row;
    int col = game->selected.col;

    if (row < 0 || col < 0 || !(game->board[row][col].type == ROOK)) // nothing selected
    return ;
    for (int i = 1; i < 8; i++) { // going down
        if (game->selected.row + i <= 7 && game->cursor.col == game->selected.col && game->cursor.row == game->selected.row + i && (!(game->board[game->cursor.row][game->cursor.col].type) || (game->board[game->selected.row][game->selected.col].color != game->board[game->cursor.row][game->cursor.col].color))) {
            update_game_info(game);
            return ;
        }
        if (game->selected.row + i > 7 || game->board[game->selected.row + i][game->selected.col].type)
            break ;
    }
    for (int i = 1; i < 8; i++) { // going up
        if (game->selected.row - i >= 0 && game->cursor.col == game->selected.col && game->cursor.row == game->selected.row - i && (!(game->board[game->cursor.row][game->cursor.col].type) || (game->board[game->selected.row][game->selected.col].color != game->board[game->cursor.row][game->cursor.col].color))) {
            update_game_info(game);
            return ;            
        }
        if (game->selected.row - i < 0 || game->board[game->selected.row - i][game->selected.col].type)
            break ;
    }
    for (int i = 1; i < 8; i++) { // going right
        if (game->selected.col + i <= 7 && game->cursor.col == game->selected.col + i && game->cursor.row == game->selected.row && (!(game->board[game->cursor.row][game->cursor.col].type) || (game->board[game->selected.row][game->selected.col].color != game->board[game->cursor.row][game->cursor.col].color))) {
            update_game_info(game);
            return ;
        }
        if (game->selected.col + i > 7 || game->board[game->selected.row][game->selected.col + i].type)
        break ;
    }
    for (int i = 1; i < 8; i++) {  // going left
        if (game->selected.col - i >= 0 && game->cursor.col == game->selected.col - i && game->cursor.row == game->selected.row && (!(game->board[game->cursor.row][game->cursor.col].type) || (game->board[game->selected.row][game->selected.col].color != game->board[game->cursor.row][game->cursor.col].color))) {
            update_game_info(game);
            return ;
        }
        if (game->selected.col - i < 0 || game->board[game->selected.row][game->selected.col - i].type)
            break ;
    }
}
