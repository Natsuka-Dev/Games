#include "../all.h"

static void update_game_info(t_game *game) {
    game->board[game->cursor.row][game->cursor.col].color = game->turn;
    game->board[game->cursor.row][game->cursor.col].type = KNIGHT;
    game->board[game->selected.row][game->selected.col].type = 0;
    game->selected = (t_pos){-1, -1};
    game->en_passant = (t_pos){-1, -1};
    game->turn = (game->turn) ? 0 : 1;
    game->moves++;
    cancel_castling(game);
}

void move_knight(t_game *game) {
    int row = game->selected.row;
    int col = game->selected.col;
    const int forward[8] = {2, -2, 0, 0, 2, -2, 0, 0};
    const int sign[8] = {0, 0, 1, -1, 0, 0, -1, 1};

    if (row < 0 || col < 0 || !(game->board[row][col].type == KNIGHT)) // nothing selected
        return ;
    for (int a = 0; a < 8; a++) {
        t_game copy = *game;
        if ((game->selected.row + (forward[a] + sign[a])) > 7 || (game->selected.col + forward[7 - a] + sign[7 - a]) > 7 || (game->selected.col + (forward[7 - a] + sign[7 - a])) < 0 || (game->selected.row + forward[a] + sign[a]) < 0 || (game->board[game->selected.row + (forward[a] + sign[a])][(game->selected.col + (forward[7 - a] + sign[7 - a]))].type && game->board[game->selected.row + (forward[a] + sign[a])][(game->selected.col + (forward[7 - a] + sign[7 - a]))].color == game->turn))
            continue ;
        copy.board[row + forward[a] + sign[a]][col + forward[7 - a] + sign[7 - a]].color = (game->turn == C_WHITE) ? C_WHITE : C_BLACK;
        copy.board[row + forward[a] + sign[a]][col + forward[7 - a] + sign[7 - a]].type = KNIGHT;
        copy.board[row][col].type = NONE;
        if (!is_check(&copy, (game->turn == C_WHITE) ? C_WHITE : C_BLACK, (t_pos){-1, -1}) && game->cursor.row == game->selected.row + forward[a] + sign[a] && game->cursor.col == game->selected.col + forward[7 - a] + sign[7 - a] && (!game->board[game->cursor.row][game->cursor.col].type || game->board[game->cursor.row][game->cursor.col].color != game->turn)) {
            update_game_info(game);
            break ;
        }
    }
}
