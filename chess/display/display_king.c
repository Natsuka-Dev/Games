#include <ncursesw/curses.h>

#include "../all.h"

static int castling_info(t_game *game) { // is there any check on empty boxes?
    int solutions = 0;

    if (game->status != ONGOING)
        return (solutions);
    if (game->turn == C_WHITE) { // e1 f1 g1
        if (!is_check(game, game->turn, (t_pos){7, 6}) && !is_check(game, game->turn, (t_pos){7, 5}) && !is_check(game, game->turn, (t_pos){7, 4}) && game->castling.white_short_castling && !game->board[7][5].type && !game->board[7][6].type && game->board[7][7].type == ROOK && game->board[7][7].color == game->turn) {
            solutions++;
            for (int i = 6; i > 4; i--) {
                attron(COLOR_PAIR(12 + (i & 1)));
                mvaddnwstr((7) * 5 + 5, (i) * 13 + 7 + 6, CIRCLE, 1);
                attroff(COLOR_PAIR(12 + (i & 1)));
            }
        }
        if (!is_check(game, game->turn, (t_pos){7, 4}) && !is_check(game, game->turn, (t_pos){7, 3}) && !is_check(game, game->turn, (t_pos){7, 2}) && game->castling.white_long_castling && !game->board[7][3].type && !game->board[7][2].type && !game->board[7][1].type && game->board[7][0].type == ROOK && game->board[7][0].color == game->turn) {
            solutions++;
            for (int i = 3; i > 1; i--) {
                attron(COLOR_PAIR(12 + (i & 1)));
                mvaddnwstr((7) * 5 + 5, (i) * 13 + 7 + 6, CIRCLE, 1);
                attroff(COLOR_PAIR(12 + (i & 1)));
            }
        }
    }
    if (game->turn == C_BLACK) {
        if (!is_check(game, game->turn, (t_pos){0, 6}) && !is_check(game, game->turn, (t_pos){0, 5}) && !is_check(game, game->turn, (t_pos){0, 4}) && game->castling.black_short_castling && !game->board[0][5].type && !game->board[0][6].type && game->board[0][7].type == ROOK && game->board[0][7].color == game->turn) {
            solutions++;
            for (int i = 6; i > 4; i--) {
                attron(COLOR_PAIR(12 + !(i & 1)));
                mvaddnwstr((0) * 5 + 5, (i) * 13 + 7 + 6, CIRCLE, 1);
                attroff(COLOR_PAIR(12 + !(i & 1)));
            }
        }
        if (!is_check(game, game->turn, (t_pos){0, 4}) && !is_check(game, game->turn, (t_pos){0, 3}) && !is_check(game, game->turn, (t_pos){0, 2}) && game->castling.black_long_castling && !game->board[0][3].type && !game->board[0][2].type && !game->board[0][1].type && game->board[0][0].type == ROOK && game->board[0][0].color == game->turn) {
            solutions++;
            for (int i = 3; i > 1; i--) {
                attron(COLOR_PAIR(12 + !(i & 1)));
                mvaddnwstr((0) * 5 + 5, (i) * 13 + 7 + 6, CIRCLE, 1);
                attroff(COLOR_PAIR(12 + !(i & 1)));
            }
        }
    }
    return (solutions);
}

static int next_to_king(t_pos king, int row, int col) { // 1 if (row, col) touches the king
    return (col - king.col > -2 && col - king.col < 2 && row - king.row > -2 && row - king.row < 2);
}

static int king_square_info(t_game *game, t_pos ennemy_king, int row, int col) { // circle or tint on one square around the king
    t_game  copy = *game;
    t_pos king = king_pos(game, (game->turn == C_WHITE) ? C_WHITE : C_BLACK);
    int solutions = 0;

    if (row < 0 || row > 7 || col < 0 || col > 7 || next_to_king(ennemy_king, row, col))
        return (0);
    if (game->board[row][col].type && game->board[row][col].color == game->turn)
        return (0);
    copy.board[king.row][king.col].type = NONE; // the king must not hide the attack with its own body
    if (is_check(&copy, (game->turn == C_WHITE) ? C_WHITE : C_BLACK, (t_pos){row, col}))
        return (0);
    if (!game->board[row][col].type) {
        solutions++;
        attron(COLOR_PAIR(12 + !((row + col) & 1)));
        mvaddnwstr(row * 5 + 5, col * 13 + 7 + 6, CIRCLE, 1);
        attroff(COLOR_PAIR(12 + !((row + col) & 1)));
    }
    else {
        solutions++;
        for (int k = 0; k < 5; k++)
            mvchgat(row * 5 + k + 3, col * 13 + 7, 13, A_BOLD, 17 - ((row + col) & 1), NULL);
    }
    return (solutions);
}

int display_king_info(t_game *game, t_pos pos) {
    int         row = game->selected.row;
    int         col = game->selected.col;
    const int   rows[8] = {1, -1, 0, 0, 1, -1, -1, 1};
    const int   cols[8] = {0, 0, 1, -1, 1, -1, 1, -1};
    int         solutions = 0;
    t_pos       ennemy_king = king_pos(game, (game->turn) == 0 ? 1 : 0);

    if (pos.col >= 0) {
        row = pos.row;
        col = pos.col;
    }
    if (row < 0 || col < 0 || !(game->board[row][col].type == KING)) // nothing selected
        return (0);
    for (int a = 0; a < 8; a++) {
        solutions += king_square_info(game, ennemy_king, row + rows[a], col + cols[a]);
    }
    solutions += castling_info(game);
    return (solutions);
}
