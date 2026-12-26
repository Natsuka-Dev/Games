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

static void castling(t_game *game) { // more verifications necessary
    if (game->status != ONGOING)
        return ;
    if (!game->cursor.row) { // C_BLACK
        if (!is_check(game, game->turn, (t_pos){0, 4}) && !is_check(game, game->turn, (t_pos){0, 3}) && !is_check(game, game->turn, (t_pos){0, 2}) && !game->board[0][3].type && !game->board[0][2].type && !game->board[0][1].type && game->castling.black_long_castling && game->cursor.col == 2) {
            game->castling.black_long_castling = false;
            game->castling.black_short_castling = false;
            game->board[game->cursor.row][game->cursor.col].type = KING;
            game->board[game->cursor.row][game->cursor.col].color = (game->turn == C_WHITE) ? C_WHITE : C_BLACK;
            game->board[game->selected.row][game->selected.col].type = 0;
            game->board[game->cursor.row][game->cursor.col + 1].type = KING;
            game->board[game->cursor.row][game->cursor.col + 1].color = (game->turn == C_WHITE) ? C_WHITE : C_BLACK;
            game->board[0][0].type = 0;
            game->selected = (t_pos){-1, -1};
            game->en_passant = (t_pos){-1, -1};
            game->turn = (game->turn) ? 0 : 1;
            game->moves++;
            return ;
        }
        if (!is_check(game, game->turn, (t_pos){0, 6}) && !is_check(game, game->turn, (t_pos){0, 5}) && !is_check(game, game->turn, (t_pos){0, 4}) && !game->board[0][5].type && !game->board[0][6].type && game->castling.black_short_castling && game->cursor.col == 6) {
            game->castling.black_short_castling = false;
            game->castling.black_long_castling = false;
            game->board[game->cursor.row][game->cursor.col].type = KING;
            game->board[game->cursor.row][game->cursor.col].color = (game->turn == C_WHITE) ? C_WHITE : C_BLACK;
            game->board[game->selected.row][game->selected.col].type = 0;
            game->board[game->cursor.row][game->cursor.col - 1].type = KING;
            game->board[game->cursor.row][game->cursor.col - 1].color = (game->turn == C_WHITE) ? C_WHITE : C_BLACK;
            game->board[0][7].type = 0;
            game->selected = (t_pos){-1, -1};
            game->en_passant = (t_pos){-1, -1};
            game->turn = (game->turn) ? 0 : 1;
            game->moves++;
            return ;
        }
    }
    if (game->cursor.row == 7) { // C_WHITE
        if (!is_check(game, game->turn, (t_pos){7, 4}) && !is_check(game, game->turn, (t_pos){7, 3}) && !is_check(game, game->turn, (t_pos){7, 2}) && !game->board[7][3].type && !game->board[7][2].type && !game->board[7][1].type &&game->castling.white_long_castling && game->cursor.col == 2) {
            game->castling.white_long_castling = false;
            game->castling.white_short_castling = false;
            game->board[game->cursor.row][game->cursor.col].type = KING;
            game->board[game->cursor.row][game->cursor.col].color = (game->turn == C_WHITE) ? C_WHITE : C_BLACK;
            game->board[game->selected.row][game->selected.col].type = 0;
            game->board[game->cursor.row][game->cursor.col + 1].type = ROOK;
            game->board[game->cursor.row][game->cursor.col + 1].color = (game->turn == C_WHITE) ? C_WHITE : C_BLACK;
            game->board[7][0].type = 0;
            game->selected = (t_pos){-1, -1};
            game->en_passant = (t_pos){-1, -1};
            game->turn = (game->turn) ? 0 : 1;
            game->moves++;
            return ;
        }
        if (!is_check(game, game->turn, (t_pos){7, 6}) && !is_check(game, game->turn, (t_pos){7, 5}) && !is_check(game, game->turn, (t_pos){7, 4}) && !game->board[7][5].type && !game->board[7][6].type && game->castling.white_short_castling && game->cursor.col == 6) {
            game->castling.white_long_castling = false;
            game->castling.white_short_castling = false;
            game->board[game->cursor.row][game->cursor.col].type = KING;
            game->board[game->cursor.row][game->cursor.col].color = (game->turn == C_WHITE) ? C_WHITE : C_BLACK;
            game->board[game->selected.row][game->selected.col].type = 0;
            game->board[game->cursor.row][game->cursor.col - 1].type = ROOK;
            game->board[game->cursor.row][game->cursor.col - 1].color = (game->turn == C_WHITE) ? C_WHITE : C_BLACK;
            game->board[7][7].type = 0;
            game->selected = (t_pos){-1, -1};
            game->en_passant = (t_pos){-1, -1};
            game->turn = (game->turn) ? 0 : 1;
            game->moves++;
            return ;
        }
    }
}

void move_king(t_game *game) {
    int     row = game->selected.row;
    int     col = game->selected.col;
    t_pos   ennemy_king = king_pos(game, (game->turn) == 0 ? 1 : 0);
    t_game  copy = *game;

    if (game->cursor.col - ennemy_king.col > -2 && game->cursor.col - ennemy_king.col < 2 && game->cursor.row - ennemy_king.row > -2 && game->cursor.row - ennemy_king.row < 2) // impossible to move a king next to another one
        return ;
    if (row < 0 || col < 0 || !(game->board[row][col].type == KING)) // nothing selected
        return ;
    if (row + 1 < 8) {
        copy.board[row + 1][col].color = (game->turn == C_WHITE) ? C_WHITE : C_BLACK;
        copy.board[row + 1][col].type = ROOK;
        copy.board[row][col].type = NONE;
        if (!is_check(&copy, (game->turn == C_WHITE) ? C_WHITE : C_BLACK, (t_pos){row + 1, col}) && game->selected.row + 1 < 8 && game->selected.row + 1 == game->cursor.row && game->selected.col == game->cursor.col && (!game->board[game->cursor.row][game->cursor.col].type || game->board[row + 1][col].color != game->turn)) {
            update_game_info(game);
            return ;
        }
    }
    if (row - 1 >= 0) {
        copy = *game;
        copy.board[row - 1][col].color = (game->turn == C_WHITE) ? C_WHITE : C_BLACK;
        copy.board[row - 1][col].type = ROOK;
        copy.board[row][col].type = NONE;
        if (!is_check(&copy, (game->turn == C_WHITE) ? C_WHITE : C_BLACK, (t_pos){row - 1, col}) && game->selected.row - 1 >= 0 && game->selected.row - 1 == game->cursor.row && game->selected.col == game->cursor.col && (!game->board[game->cursor.row][game->cursor.col].type || game->board[row - 1][col].color != game->turn)) {
            update_game_info(game);
            return ;
        }
    }
    if (col + 1 < 8) {
        copy = *game;
        copy.board[row][col + 1].color = (game->turn == C_WHITE) ? C_WHITE : C_BLACK;
        copy.board[row][col + 1].type = ROOK;
        copy.board[row][col].type = NONE;
        if (!is_check(&copy, (game->turn == C_WHITE) ? C_WHITE : C_BLACK, (t_pos){row, col + 1}) && game->selected.col + 1 < 8 && game->selected.col + 1 == game->cursor.col && game->selected.row == game->cursor.row && (!game->board[game->cursor.row][game->cursor.col].type || game->board[row][col + 1].color != game->turn)) {
            update_game_info(game);
            return ;
        }
    }
    if (col - 1 >= 0) {
        copy = *game;
        copy.board[row][col - 1].color = (game->turn == C_WHITE) ? C_WHITE : C_BLACK;
        copy.board[row][col - 1].type = ROOK;
        copy.board[row][col].type = NONE;
        if (!is_check(&copy, (game->turn == C_WHITE) ? C_WHITE : C_BLACK, (t_pos){row, col - 1}) && game->selected.col - 1 >= 0 && game->selected.col - 1 == game->cursor.col && game->selected.row == game->cursor.row && (!game->board[game->cursor.row][game->cursor.col].type || game->board[row][col - 1].color != game->turn)) {
            update_game_info(game);
            return ;
        }
    }
    if (row + 1 < 8 && col + 1 < 8) {
        copy = *game;
        copy.board[row + 1][col + 1].color = (game->turn == C_WHITE) ? C_WHITE : C_BLACK;
        copy.board[row + 1][col + 1].type = ROOK;
        copy.board[row][col].type = NONE;
        if (!is_check(&copy, (game->turn == C_WHITE) ? C_WHITE : C_BLACK, (t_pos){row + 1, col + 1}) && game->selected.row + 1 < 8 && game->selected.col + 1 < 8 && game->selected.row + 1 == game->cursor.row && game->selected.col + 1 == game->cursor.col && (!game->board[game->cursor.row][game->cursor.col].type || game->board[row + 1][col + 1].color != game->turn)) {
            update_game_info(game);
            return ;
        }
    }
    if (row - 1 >= 0 && col - 1 >= 0) {
        copy = *game;
        copy.board[row - 1][col - 1].color = (game->turn == C_WHITE) ? C_WHITE : C_BLACK;
        copy.board[row - 1][col - 1].type = ROOK;
        copy.board[row][col].type = NONE;
        if (!is_check(&copy, (game->turn == C_WHITE) ? C_WHITE : C_BLACK, (t_pos){row - 1, col - 1}) && game->selected.row - 1 >= 0 && game->selected.col - 1 >= 0 && game->selected.row - 1 == game->cursor.row && game->selected.col - 1 == game->cursor.col && (!game->board[game->cursor.row][game->cursor.col].type || game->board[row - 1][col - 1].color != game->turn)) {
            update_game_info(game);
            return ;
        }
    }
    if (row - 1 >= 0 && col + 1 < 8) {
        copy = *game;
        copy.board[row - 1][col + 1].color = (game->turn == C_WHITE) ? C_WHITE : C_BLACK;
        copy.board[row - 1][col + 1].type = ROOK;
        copy.board[row][col].type = NONE;
        if (!is_check(&copy, (game->turn == C_WHITE) ? C_WHITE : C_BLACK, (t_pos){row - 1, col + 1}) && game->selected.row - 1 >= 0 && game->selected.col + 1 < 8 && game->selected.row - 1 == game->cursor.row && game->selected.col + 1 == game->cursor.col && (!game->board[game->cursor.row][game->cursor.col].type || game->board[row - 1][col + 1].color != game->turn)) {
            update_game_info(game);
            return ;
        }
    }
    if (row + 1 < 8 && col - 1 >= 0) {
        copy = *game;
        copy.board[row + 1][col - 1].color = (game->turn == C_WHITE) ? C_WHITE : C_BLACK;
        copy.board[row + 1][col - 1].type = ROOK;
        copy.board[row][col].type = NONE;
        if (!is_check(&copy, (game->turn == C_WHITE) ? C_WHITE : C_BLACK, (t_pos){row + 1, col - 1}) && game->selected.row + 1 < 8 && game->selected.col - 1 >= 0 && game->selected.row + 1 == game->cursor.row && game->selected.col - 1 == game->cursor.col && (!game->board[game->cursor.row][game->cursor.col].type || game->board[row + 1][col - 1].color != game->turn)) {
            update_game_info(game);
            return ;
        }
    }
    castling(game);
}
