#include <ncursesw/curses.h>

#include "../all.h"

static void castling_info(t_game *game) { // is there any check on empty boxes?
    if (game->status != ONGOING)
        return ;
    if (game->turn == C_WHITE) { // e1 f1 g1
        if (!is_check(game, game->turn, (t_pos){7, 6}) && !is_check(game, game->turn, (t_pos){7, 5}) && !is_check(game, game->turn, (t_pos){7, 4}) && game->castling.white_short_castling && !game->board[7][5].type && !game->board[7][6].type && game->board[7][7].type == ROOK && game->board[7][7].color == game->turn) {
            for (int i = 6; i > 4; i--) {
                attron(COLOR_PAIR(12 + (i & 1)));
                mvaddnwstr((7) * 5 + 5, (i) * 13 + 7 + 6, CIRCLE, 1);
                attroff(COLOR_PAIR(12 + (i & 1)));
            }
        }
        if (!is_check(game, game->turn, (t_pos){7, 4}) && !is_check(game, game->turn, (t_pos){7, 3}) && !is_check(game, game->turn, (t_pos){7, 2}) && game->castling.white_long_castling && !game->board[7][3].type && !game->board[7][2].type && !game->board[7][1].type && game->board[7][0].type == ROOK && game->board[7][0].color == game->turn) {
            for (int i = 3; i > 1; i--) {
                attron(COLOR_PAIR(12 + (i & 1)));
                mvaddnwstr((7) * 5 + 5, (i) * 13 + 7 + 6, CIRCLE, 1);
                attroff(COLOR_PAIR(12 + (i & 1)));
            }
        }
    }
    if (game->turn == C_BLACK) {
        if (!is_check(game, game->turn, (t_pos){0, 6}) && !is_check(game, game->turn, (t_pos){0, 5}) && !is_check(game, game->turn, (t_pos){0, 4}) && game->castling.black_short_castling && !game->board[0][5].type && !game->board[0][6].type && game->board[0][7].type == ROOK && game->board[0][7].color == game->turn) {
            for (int i = 6; i > 4; i--) {
                attron(COLOR_PAIR(12 + !(i & 1)));
                mvaddnwstr((0) * 5 + 5, (i) * 13 + 7 + 6, CIRCLE, 1);
                attroff(COLOR_PAIR(12 + !(i & 1)));
            }
        }
        if (!is_check(game, game->turn, (t_pos){0, 4}) && !is_check(game, game->turn, (t_pos){0, 3}) && !is_check(game, game->turn, (t_pos){0, 2}) && game->castling.black_long_castling && !game->board[0][3].type && !game->board[0][2].type && !game->board[0][1].type && game->board[0][0].type == ROOK && game->board[0][0].color == game->turn) {
            for (int i = 3; i > 1; i--) {
                attron(COLOR_PAIR(12 + !(i & 1)));
                mvaddnwstr((0) * 5 + 5, (i) * 13 + 7 + 6, CIRCLE, 1);
                attroff(COLOR_PAIR(12 + !(i & 1)));
            }
        }
    }
}

static int next_to_king(t_pos king, int row, int col) { // 1 if (row, col) touches the king
    return (col - king.col > -2 && col - king.col < 2 && row - king.row > -2 && row - king.row < 2);
}

static void king_square_info(t_game *game, t_pos ennemy_king, int target_row, int target_col) { // circle or tint on one square around the king
    t_game  copy = *game;

    if (target_row < 0 || target_row > 7 || target_col < 0 || target_col > 7 || next_to_king(ennemy_king, target_row, target_col))
        return ;
    if (game->board[target_row][target_col].type && game->board[target_row][target_col].color == game->turn)
        return ;
    copy.board[game->selected.row][game->selected.col].type = NONE; // the king must not hide the attack with its own body
    if (is_check(&copy, (game->turn == C_WHITE) ? C_WHITE : C_BLACK, (t_pos){target_row, target_col}))
        return ;
    if (!game->board[target_row][target_col].type) {
        attron(COLOR_PAIR(12 + !((target_row + target_col) & 1)));
        mvaddnwstr(target_row * 5 + 5, target_col * 13 + 7 + 6, CIRCLE, 1);
        attroff(COLOR_PAIR(12 + !((target_row + target_col) & 1)));
    }
    else {
        for (int k = 0; k < 5; k++)
            mvchgat(target_row * 5 + k + 3, target_col * 13 + 7, 13, A_BOLD, 17 - ((target_row + target_col) & 1), NULL);
    }
}

void display_king_info(t_game *game) {
    int         row = game->selected.row;
    int         col = game->selected.col;
    t_pos       ennemy_king = king_pos(game, (game->turn) == 0 ? 1 : 0);
    const int   rows[8] = {1, -1, 0, 0, 1, -1, -1, 1};
    const int   cols[8] = {0, 0, 1, -1, 1, -1, 1, -1};

    if (row < 0 || col < 0 || !(game->board[row][col].type == KING)) // nothing selected
        return ;
    for (int a = 0; a < 8; a++)
        king_square_info(game, ennemy_king, row + rows[a], col + cols[a]);
    castling_info(game);
}
