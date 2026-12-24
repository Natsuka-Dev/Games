# include "../all.h"

t_pos king_pos(t_game *game, t_color color) {
    t_pos king = {7, 4};
    for (int x = 0; x < 8; x++) {
        for (int y = 0; y < 8; y++) {
            if (game->board[x][y].type == KING && game->board[x][y].color == color) {
                king.row = x;
                king.col = y;
                return (king);
            }
        }
    }
    return (king);
}

static int next_to_king(t_pos king, int row, int col) { // 1 if (row, col) touches the king
    return (col - king.col > -2 && col - king.col < 2 && row - king.row > -2 && row - king.row < 2);
}

bool is_check(t_game *game, t_color color, t_pos pos) {
    t_pos king = king_pos(game, color);
    int check = 0;
    int row = king.row;
    int col = king.col;
    const int sign[4] = {-1, 1, 0, 0};
    const int forward[8] = {2, -2, 0, 0, 2, -2, 0, 0};
    const int sides[8] = {0, 0, 1, -1, 0, 0, -1, 1};

    if (pos.row != -1 && pos.col != -1) {
        row = pos.row;
        col = pos.col;
    }
    for (int a = 0; a < 2; a++) {
        for (int b = 0; b < 2; b++) {
            for (int i = 1; i < 8; i++) { // diagonals
                if (row + sign[a] * i > 7 || row + sign[a] * i < 0 || col + sign[b] * i > 7 || col + sign[b] * i < 0 || (game->board[row + sign[a] * i][col + sign[b] * i].type && game->board[row + sign[a] * i][col + sign[b] * i].color == color) || game->board[row + sign[a] * i][col + sign[b] * i].type == PAWN || game->board[row + sign[a] * i][col + sign[b] * i].type == ROOK || game->board[row + sign[a] * i][col + sign[b] * i].type == KNIGHT || game->board[row + sign[a] * i][col + sign[b] * i].type == KING)
                    break ;
                else if (game->board[row + sign[a] * i][col + sign[b] * i].type) {
                    if (pos.row == -1 && pos.col == -1)
                        game->status = CHECK;
                    check++;
                    break ;
                }
            }
        }
    }
    for (int a = 0; a < 4; a++) {
        for (int i = 1; i < 8; i++) { // lines
            if (row + sign[a] * i > 7 || row + sign[a] * i < 0 || col + sign[3 - a] * i > 7 || col + sign[3 - a] * i < 0 || (game->board[row + sign[a] * i][col + sign[3 - a] * i].type && game->board[row + sign[a] * i][col + sign[3 - a] * i].color == color) || game->board[row + sign[a] * i][col + sign[3 - a] * i].type == PAWN || game->board[row + sign[a] * i][col + sign[3 - a] * i].type == BISHOP || game->board[row + sign[a] * i][col + sign[3 - a] * i].type == KNIGHT || game->board[row + sign[a] * i][col + sign[3 - a] * i].type == KING)
                break ;
            else if (game->board[row + sign[a] * i][col + sign[3 - a] * i].type) {
                if (pos.row == -1 && pos.col == -1)
                    game->status = CHECK;
                check++;
                break ;
            }
        }
    }
    for (int a = 0; a < 2; a++) { // PAWNS
        if (row + sign[color] >= 0 && row + sign[color] < 8 && col + sign[a] >= 0 && col + sign[a] < 8 && game->board[row + sign[color]][col + sign[a]].type == PAWN && game->board[row + sign[color]][col + sign[a]].color != color) {
            if (pos.row == -1 && pos.col == -1)
                game->status = CHECK;
            check++;
            break ;
        }
    }
    for (int a = 0; a < 8; a++) { // KNIGHTS
        if ((row + (forward[a] + sides[a])) > 7 || (col + forward[7 - a] + sides[7 - a]) > 7 || (col + (forward[7 - a] + sides[7 - a])) < 0 || (row + forward[a] + sides[a]) < 0 || (game->board[row + (forward[a] + sides[a])][(col + (forward[7 - a] + sides[7 - a]))].type && game->board[row + (forward[a] + sides[a])][(col + (forward[7 - a] + sides[7 - a]))].color == color) || game->board[row + (forward[a] + sides[a])][(col + (forward[7 - a] + sides[7 - a]))].type != KNIGHT)
            continue ;
        if (pos.row == -1 && pos.col == -1)
            game->status = CHECK;
        check++;
        break ;
    }
    t_pos enenmy_king = king_pos(game, (game->turn == C_WHITE) ? C_BLACK : C_WHITE);
    if (next_to_king(enenmy_king, row, col)) // ENNEMY KING
        check++;
    if (!check && pos.row == -1 && pos.col == -1)
        game->status = ONGOING;
    return (check > 0);
}
