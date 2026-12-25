#include "../all.h"

static void update_game_info(t_game *game) {
    game->board[game->cursor.row][game->cursor.col].color = game->turn;
    game->board[game->cursor.row][game->cursor.col].type = ROOK;
    game->board[game->selected.row][game->selected.col].type = 0;
    if (game->selected.row == 7 && game->selected.col == 7)
        game->castling.white_short_castling = false;
    if (game->selected.row == 0 && game->selected.col == 7)
        game->castling.black_short_castling = false;
    if (game->selected.row == 0 && game->selected.col == 0)
        game->castling.black_long_castling = false;
    if (game->selected.row == 7 && game->selected.col == 0)
        game->castling.white_long_castling = false;
    cancel_castling(game);
    game->selected = (t_pos){-1, -1};
    game->en_passant = (t_pos){-1, -1};
    game->turn = (game->turn) ? 0 : 1;
    game->moves++;
}

void cancel_castling (t_game *game) {
    if (game->board[7][7].type != ROOK || (game->board[7][7].color != C_WHITE))
        game->castling.white_short_castling = false;
    if (game->board[7][0].type != ROOK || (game->board[7][0].color != C_WHITE))
        game->castling.white_long_castling = false;
    if (game->board[0][7].type != ROOK || (game->board[0][7].color != C_BLACK))
        game->castling.black_short_castling = false;
    if (game->board[0][0].type != ROOK || (game->board[0][0].color != C_BLACK))
        game->castling.black_long_castling = false;
}

static void move_rook_info_under_check(t_game *game) {
    int     row = game->selected.row;
    int     col = game->selected.col;
    t_pos   king = king_pos(game, (game->turn == C_WHITE) ? C_WHITE : C_BLACK);

    for (int i = 1; i < 8; i++) { // going down
        t_game  copy = *game;
        if (row + i > 7)
            break ;
        copy.board[row + i][col].color = (game->turn == C_WHITE) ? C_WHITE : C_BLACK;
        copy.board[row + i][col].type = ROOK;
        copy.board[row][col].type = NONE;
        if (!is_check(&copy, (game->turn == C_WHITE) ? C_WHITE : C_BLACK, king) && (!game->board[game->selected.row + i][game->selected.col].type || (game->board[game->selected.row + i][game->selected.col].type && game->board[game->selected.row + i][game->selected.col].color != game->turn)) && game->cursor.row == game->selected.row + i && game->cursor.col == game->selected.col) {
            update_game_info(game);
            return ;
        }
        if (game->board[game->selected.row + i][game->selected.col].type)
            break ;
    }
    for (int i = 1; i < 8; i++) { // going up
        t_game  copy = *game;
        if (row - i < 0)
            break ;
        copy.board[row - i][col].color = (game->turn == C_WHITE) ? C_WHITE : C_BLACK;
        copy.board[row - i][col].type = ROOK;
        copy.board[row][col].type = NONE;
        if (!is_check(&copy, (game->turn == C_WHITE) ? C_WHITE : C_BLACK, king) && (!game->board[game->selected.row - i][game->selected.col].type || (game->board[game->selected.row - i][game->selected.col].type && game->board[game->selected.row - i][game->selected.col].color != game->turn)) && game->cursor.row == game->selected.row - i && game->cursor.col == game->selected.col) {
            update_game_info(game);
            return ;
        }
        if (game->board[game->selected.row - i][game->selected.col].type)
            break ;
    }
    for (int i = 1; i < 8; i++) { // going right
        t_game  copy = *game;
        if (col + i > 7)
            break ;
        copy.board[row][col + i].color = (game->turn == C_WHITE) ? C_WHITE : C_BLACK;
        copy.board[row][col + i].type = ROOK;
        copy.board[row][col].type = NONE;
        if (!is_check(&copy, (game->turn == C_WHITE) ? C_WHITE : C_BLACK, king) && (!game->board[game->selected.row][game->selected.col + i].type || (game->board[game->selected.row][game->selected.col + i].type && game->board[game->selected.row][game->selected.col + i].color != game->turn)) && game->cursor.row == game->selected.row && game->cursor.col == game->selected.col + i) {
            update_game_info(game);
            return ;
        }
        if (game->board[game->selected.row][game->selected.col + i].type)
            break ;
    }
    for (int i = 1; i < 8; i++) { // going left
        t_game  copy = *game;
        if (col - i < 0)
            break ;
        copy.board[row][col - i].color = (game->turn == C_WHITE) ? C_WHITE : C_BLACK;
        copy.board[row][col - i].type = ROOK;
        copy.board[row][col].type = NONE;
        if (!is_check(&copy, (game->turn == C_WHITE) ? C_WHITE : C_BLACK, king) && (!game->board[game->selected.row][game->selected.col - i].type || (game->board[game->selected.row][game->selected.col - i].type && game->board[game->selected.row][game->selected.col - i].color != game->turn)) && game->cursor.row == game->selected.row && game->cursor.col == game->selected.col - i) {
            update_game_info(game);
            return ;
        }
        if (game->board[game->selected.row][game->selected.col - i].type)
            break ;
    }
}

void move_rook(t_game *game) {
    int row = game->selected.row;
    int col = game->selected.col;
    t_pos   king = king_pos(game, (game->turn == C_WHITE) ? C_WHITE : C_BLACK);

    if (row < 0 || col < 0 || !(game->board[row][col].type == ROOK)) // nothing selected
        return ;
    if (game->status == CHECK) {
        move_rook_info_under_check(game);
        return ;
    }
    for (int i = 1; i < 8; i++) { // going down
        t_game  copy = *game;
        if (game->selected.row + i > 7)
            break ;
        copy.board[row + i][col].color = (game->turn == C_WHITE) ? C_WHITE : C_BLACK;
        copy.board[row + i][col].type = ROOK;
        copy.board[row][col].type = NONE;
        if (game->selected.row + i <= 7 && !is_check(&copy, (game->turn == C_WHITE) ? C_WHITE : C_BLACK, king) && game->cursor.col == game->selected.col && game->cursor.row == game->selected.row + i && (!(game->board[game->cursor.row][game->cursor.col].type) || (game->board[game->selected.row][game->selected.col].color != game->board[game->cursor.row][game->cursor.col].color))) {
            update_game_info(game);
            return ;
        }
        if (game->selected.row + i > 7 || game->board[game->selected.row + i][game->selected.col].type)
            break ;
    }
    for (int i = 1; i < 8; i++) { // going up
        t_game  copy = *game;
        if (game->selected.row - i < 0)
            break ;
        copy.board[row - i][col].color = (game->turn == C_WHITE) ? C_WHITE : C_BLACK;
        copy.board[row - i][col].type = ROOK;
        copy.board[row][col].type = NONE;
        if (game->selected.row - i >= 0 && !is_check(&copy, (game->turn == C_WHITE) ? C_WHITE : C_BLACK, king) && game->cursor.col == game->selected.col && game->cursor.row == game->selected.row - i && (!(game->board[game->cursor.row][game->cursor.col].type) || (game->board[game->selected.row][game->selected.col].color != game->board[game->cursor.row][game->cursor.col].color))) {
            update_game_info(game);
            return ;            
        }
        if (game->selected.row - i < 0 || game->board[game->selected.row - i][game->selected.col].type)
            break ;
    }
    for (int i = 1; i < 8; i++) { // going right
        t_game  copy = *game;
        if (game->selected.col + i > 7)
            break ;
        copy.board[row][col + i].color = (game->turn == C_WHITE) ? C_WHITE : C_BLACK;
        copy.board[row][col + i].type = ROOK;
        copy.board[row][col].type = NONE;
        if (game->selected.col + i <= 7 && !is_check(&copy, (game->turn == C_WHITE) ? C_WHITE : C_BLACK, king) && game->cursor.col == game->selected.col + i && game->cursor.row == game->selected.row && (!(game->board[game->cursor.row][game->cursor.col].type) || (game->board[game->selected.row][game->selected.col].color != game->board[game->cursor.row][game->cursor.col].color))) {
            update_game_info(game);
            return ;
        }
        if (game->selected.col + i > 7 || game->board[game->selected.row][game->selected.col + i].type)
        break ;
    }
    for (int i = 1; i < 8; i++) {  // going left
        t_game  copy = *game;
        if (game->selected.col - i < 0)
            break ;
        copy.board[row][col - i].color = (game->turn == C_WHITE) ? C_WHITE : C_BLACK;
        copy.board[row][col - i].type = ROOK;
        copy.board[row][col].type = NONE;
        if (game->selected.col - i >= 0 && !is_check(&copy, (game->turn == C_WHITE) ? C_WHITE : C_BLACK, king) && game->cursor.col == game->selected.col - i && game->cursor.row == game->selected.row && (!(game->board[game->cursor.row][game->cursor.col].type) || (game->board[game->selected.row][game->selected.col].color != game->board[game->cursor.row][game->cursor.col].color))) {
            update_game_info(game);
            return ;
        }
        if (game->selected.col - i < 0 || game->board[game->selected.row][game->selected.col - i].type)
            break ;
    }
}
