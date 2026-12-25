#include "../all.h"

static void update_game_info(t_game *game) {
    game->board[game->cursor.row][game->cursor.col].color = game->turn;
    game->board[game->cursor.row][game->cursor.col].type = QUEEN;
    game->board[game->selected.row][game->selected.col].type = 0;
    game->selected = (t_pos){-1, -1};
    game->en_passant = (t_pos){-1, -1};
    game->turn = (game->turn) ? 0 : 1;
    game->moves++;
    cancel_castling(game);
}

void move_queen(t_game *game) {
    int         row = game->selected.row;
    int         col = game->selected.col;
    const int   sign[2] = {1, -1};

    if (row < 0 || col < 0 || !(game->board[row][col].type == QUEEN)) // nothing selected
        return ;
    for (int a = 0; a < 2; a++) {
        for (int b = 0; b < 2; b++) {
            for (int i = 1; i < 8; i++) { // diagonals
                t_game copy = *game;
                if (game->selected.row + sign[a] * i > 7 || game->selected.row + sign[a] * i < 0 || game->selected.col + sign[b] * i > 7 || game->selected.col + sign[b] * i < 0 || (game->board[game->selected.row + sign[a] * i][game->selected.col + sign[b] * i].type && game->board[game->selected.row + sign[a] * i][game->selected.col + sign[b] * i].color == game->turn))
                    break ;
                copy.board[row + sign[a] * i][col + sign[b] * i].color = (game->turn == C_WHITE) ? C_WHITE : C_BLACK;
                copy.board[row + sign[a] * i][col + sign[b] * i].type = QUEEN;
                copy.board[row][col].type = NONE;
                if (!is_check(&copy, (game->turn == C_WHITE) ? C_WHITE : C_BLACK, (t_pos){-1, -1}) && game->selected.row + sign[a] * i <= 7 && game->selected.col + sign[b] * i <= 7 && game->selected.row + sign[a] * i >= 0 && game->selected.col + sign[b] * i >= 0 && game->cursor.col == game->selected.col + sign[b] * i && game->cursor.row == game->selected.row + sign[a] * i && (!(game->board[game->cursor.row][game->cursor.col].type) || (game->board[game->selected.row][game->selected.col].color != game->board[game->cursor.row][game->cursor.col].color))) {
                    update_game_info(game);
                    return ;
                }
                if (game->selected.row + sign[a] * i < 0 || game->selected.col + sign[b] * i < 0 || game->selected.row + sign[a] * i > 7 || game->selected.col + sign[b] * i > 7 || game->board[game->selected.row + sign[a] * i][game->selected.col + sign[b] * i].type)
                    break ;
            }
        }
    }
    for (int i = 1; i < 8; i++) { // going down
        t_game  copy = *game;
        if (row + i > 7)
            break ;
        copy.board[row + i][col].color = (game->turn == C_WHITE) ? C_WHITE : C_BLACK;
        copy.board[row + i][col].type = QUEEN;
        copy.board[row][col].type = NONE;
        if (!is_check(&copy, (game->turn == C_WHITE) ? C_WHITE : C_BLACK, (t_pos){-1, -1}) && (!game->board[game->selected.row + i][game->selected.col].type || (game->board[game->selected.row + i][game->selected.col].type && game->board[game->selected.row + i][game->selected.col].color != game->turn)) && game->cursor.row == game->selected.row + i && game->cursor.col == game->selected.col) {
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
        copy.board[row - i][col].type = QUEEN;
        copy.board[row][col].type = NONE;
        if (!is_check(&copy, (game->turn == C_WHITE) ? C_WHITE : C_BLACK, (t_pos){-1, -1}) && (!game->board[game->selected.row - i][game->selected.col].type || (game->board[game->selected.row - i][game->selected.col].type && game->board[game->selected.row - i][game->selected.col].color != game->turn)) && game->cursor.row == game->selected.row - i && game->cursor.col == game->selected.col) {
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
        copy.board[row][col + i].type = QUEEN;
        copy.board[row][col].type = NONE;
        if (!is_check(&copy, (game->turn == C_WHITE) ? C_WHITE : C_BLACK, (t_pos){-1, -1}) && (!game->board[game->selected.row][game->selected.col + i].type || (game->board[game->selected.row][game->selected.col + i].type && game->board[game->selected.row][game->selected.col + i].color != game->turn)) && game->cursor.row == game->selected.row && game->cursor.col == game->selected.col + i) {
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
        copy.board[row][col - i].type = QUEEN;
        copy.board[row][col].type = NONE;
        if (!is_check(&copy, (game->turn == C_WHITE) ? C_WHITE : C_BLACK, (t_pos){-1, -1}) && (!game->board[game->selected.row][game->selected.col - i].type || (game->board[game->selected.row][game->selected.col - i].type && game->board[game->selected.row][game->selected.col - i].color != game->turn)) && game->cursor.row == game->selected.row && game->cursor.col == game->selected.col - i) {
            update_game_info(game);
            return ;
        }
        if (game->board[game->selected.row][game->selected.col - i].type)
            break ;
    }
}
