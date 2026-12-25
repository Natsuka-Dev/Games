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

void display_king_info(t_game *game) {
    int row = game->selected.row;
    int col = game->selected.col;
    t_pos ennemy_king = king_pos(game, (game->turn) == 0 ? 1 : 0);
    if (row < 0 || col < 0 || !(game->board[row][col].type == KING)) // nothing selected
        return ;
    attron(COLOR_PAIR(12 + ((row + col) & 1)));
    t_game  copy = *game;
    copy.board[row + 1][col].color = (game->turn == C_WHITE) ? C_WHITE : C_BLACK;
    copy.board[row + 1][col].type = KING;
    copy.board[row][col].type = NONE;
    if (game->selected.row + 1 < 8 && !next_to_king(ennemy_king, row + 1, col)) {
        if (!game->board[game->selected.row + 1][game->selected.col].type && !is_check(&copy, (game->turn == C_WHITE) ? C_WHITE : C_BLACK, (t_pos){game->selected.row + 1, game->selected.col}))
            mvaddnwstr((row + 1) * 5 + 5, (col) * 13 + 7 + 6, CIRCLE, 1);
        else if (!is_check(&copy, (game->turn == C_WHITE) ? C_WHITE : C_BLACK, (t_pos){row + 1, col}) && game->board[game->selected.row + 1][game->selected.col].type && game->board[game->selected.row + 1][game->selected.col].color != game->turn) {
            for (int k = 0; k < 5; k++) {
                mvchgat((game->selected.row + 1) * 5 + k + 3, (game->selected.col) * 13 + 7, 13, A_BOLD, 17 - (((game->selected.row + 1) + (game->selected.col)) & 1), NULL);
            }
        }
    }
    copy.board[row - 1][col].color = (game->turn == C_WHITE) ? C_WHITE : C_BLACK;
    copy.board[row - 1][col].type = KING;
    copy.board[row + 1][col].type = NONE;
    if (game->selected.row - 1 >= 0 && !next_to_king(ennemy_king, row - 1, col)) {
        if (!game->board[game->selected.row - 1][game->selected.col].type && !is_check(&copy, (game->turn == C_WHITE) ? C_WHITE : C_BLACK, (t_pos){game->selected.row - 1, game->selected.col}))
            mvaddnwstr((row - 1) * 5 + 5, (col) * 13 + 7 + 6, CIRCLE, 1);
        else if (!is_check(&copy, (game->turn == C_WHITE) ? C_WHITE : C_BLACK, (t_pos){row - 1, col}) && game->board[game->selected.row - 1][game->selected.col].type && game->board[game->selected.row - 1][game->selected.col].color != game->turn) {
            for (int k = 0; k < 5; k++) {
                mvchgat((game->selected.row - 1) * 5 + k + 3, (game->selected.col) * 13 + 7, 13, A_BOLD, 17 - (((game->selected.row - 1) + (game->selected.col)) & 1), NULL);
            }
        }
    }
    copy.board[row][col + 1].color = (game->turn == C_WHITE) ? C_WHITE : C_BLACK;
    copy.board[row][col + 1].type = KING;
    copy.board[row - 1][col].type = NONE;
    if (game->selected.col + 1 < 8 && !next_to_king(ennemy_king, row, col + 1)) {
        if (!game->board[game->selected.row][game->selected.col + 1].type && !is_check(&copy, (game->turn == C_WHITE) ? C_WHITE : C_BLACK, (t_pos){game->selected.row, game->selected.col + 1}))
            mvaddnwstr((row) * 5 + 5, (col + 1) * 13 + 7 + 6, CIRCLE, 1);
        else if (!is_check(&copy, (game->turn == C_WHITE) ? C_WHITE : C_BLACK, (t_pos){row, col + 1}) && game->board[game->selected.row][game->selected.col + 1].type && game->board[game->selected.row][game->selected.col + 1].color != game->turn) {
            for (int k = 0; k < 5; k++) {
                mvchgat((game->selected.row) * 5 + k + 3, (game->selected.col + 1) * 13 + 7, 13, A_BOLD, 17 - (((game->selected.row) + (game->selected.col + 1)) & 1), NULL);
            }
        }
    }
    copy.board[row][col - 1].color = (game->turn == C_WHITE) ? C_WHITE : C_BLACK;
    copy.board[row][col - 1].type = KING;
    copy.board[row][col + 1].type = NONE;
    if (game->selected.col - 1 >= 0 && !next_to_king(ennemy_king, row, col - 1)) {
        if (!game->board[game->selected.row][game->selected.col - 1].type && !is_check(&copy, (game->turn == C_WHITE) ? C_WHITE : C_BLACK, (t_pos){game->selected.row, game->selected.col - 1}))
            mvaddnwstr((row) * 5 + 5, (col - 1) * 13 + 7 + 6, CIRCLE, 1);
        else if (!is_check(&copy, (game->turn == C_WHITE) ? C_WHITE : C_BLACK, (t_pos){row, col - 1}) && game->board[game->selected.row][game->selected.col - 1].type && game->board[game->selected.row][game->selected.col - 1].color != game->turn) {
            for (int k = 0; k < 5; k++) {
                mvchgat((game->selected.row) * 5 + k + 3, (game->selected.col - 1) * 13 + 7, 13, A_BOLD, 17 - (((game->selected.row) + (game->selected.col - 1)) & 1), NULL);
            }
        }
    }
    attron(COLOR_PAIR(12 + ((row + col) & 1)));
    attron(COLOR_PAIR(12 + !((row + col) & 1)));
    copy.board[row + 1][col + 1].color = (game->turn == C_WHITE) ? C_WHITE : C_BLACK;
    copy.board[row + 1][col + 1].type = KING;
    copy.board[row][col - 1].type = NONE;
    if (game->selected.row + 1 < 8 && game->selected.col + 1 < 8 && !next_to_king(ennemy_king, row + 1, col + 1)) {
        if (!game->board[game->selected.row + 1][game->selected.col + 1].type && !is_check(&copy, (game->turn == C_WHITE) ? C_WHITE : C_BLACK, (t_pos){game->selected.row + 1, game->selected.col + 1}))
            mvaddnwstr((row + 1) * 5 + 5, (col + 1) * 13 + 7 + 6, CIRCLE, 1);
        else if (!is_check(&copy, (game->turn == C_WHITE) ? C_WHITE : C_BLACK, (t_pos){row + 1, col + 1}) && game->board[game->selected.row + 1][game->selected.col + 1].type && game->board[game->selected.row + 1][game->selected.col + 1].color != game->turn) {
            for (int k = 0; k < 5; k++) {
                mvchgat((game->selected.row + 1) * 5 + k + 3, (game->selected.col + 1) * 13 + 7, 13, A_BOLD, 17 - (((game->selected.row + 1) + (game->selected.col + 1)) & 1), NULL);
            }
        }
    }
    copy.board[row - 1][col - 1].color = (game->turn == C_WHITE) ? C_WHITE : C_BLACK;
    copy.board[row - 1][col - 1].type = KING;
    copy.board[row + 1][col + 1].type = NONE;
    if (game->selected.row - 1 >= 0 && game->selected.col - 1 >= 0 && !next_to_king(ennemy_king, row - 1, col - 1)) {
        if (!game->board[game->selected.row - 1][game->selected.col - 1].type && !is_check(&copy, (game->turn == C_WHITE) ? C_WHITE : C_BLACK, (t_pos){game->selected.row - 1, game->selected.col - 1}))
            mvaddnwstr((row - 1) * 5 + 5, (col - 1) * 13 + 7 + 6, CIRCLE, 1);
        else if (!is_check(&copy, (game->turn == C_WHITE) ? C_WHITE : C_BLACK, (t_pos){row - 1, col - 1}) && game->board[game->selected.row - 1][game->selected.col - 1].type && game->board[game->selected.row - 1][game->selected.col - 1].color != game->turn) {
            for (int k = 0; k < 5; k++) {
                mvchgat((game->selected.row - 1) * 5 + k + 3, (game->selected.col - 1) * 13 + 7, 13, A_BOLD, 17 - (((game->selected.row - 1) + (game->selected.col - 1)) & 1), NULL);
            }
        }
    }
    copy.board[row + 1][col - 1].color = (game->turn == C_WHITE) ? C_WHITE : C_BLACK;
    copy.board[row + 1][col - 1].type = KING;
    copy.board[row - 1][col - 1].type = NONE;
    if (game->selected.row + 1 < 8 && game->selected.col - 1 >= 0 && !next_to_king(ennemy_king, row + 1, col - 1)) {
        if (!game->board[game->selected.row + 1][game->selected.col - 1].type && !is_check(&copy, (game->turn == C_WHITE) ? C_WHITE : C_BLACK, (t_pos){game->selected.row + 1, game->selected.col - 1}))
            mvaddnwstr((row + 1) * 5 + 5, (col - 1) * 13 + 7 + 6, CIRCLE, 1);
        else if (!is_check(&copy, (game->turn == C_WHITE) ? C_WHITE : C_BLACK, (t_pos){row + 1, col - 1}) && game->board[game->selected.row + 1][game->selected.col - 1].type && game->board[game->selected.row + 1][game->selected.col - 1].color != game->turn) {
            for (int k = 0; k < 5; k++) {
                mvchgat((game->selected.row + 1) * 5 + k + 3, (game->selected.col - 1) * 13 + 7, 13, A_BOLD, 17 - (((game->selected.row + 1) + (game->selected.col - 1)) & 1), NULL);
            }
        }
    }
    copy.board[row - 1][col + 1].color = (game->turn == C_WHITE) ? C_WHITE : C_BLACK;
    copy.board[row - 1][col + 1].type = KING;
    copy.board[row + 1][col - 1].type = NONE;
    if (game->selected.row - 1 >= 0 && game->selected.col + 1 < 8 && !next_to_king(ennemy_king, row - 1, col + 1)) {
        if (!game->board[game->selected.row - 1][game->selected.col + 1].type && !is_check(&copy, (game->turn == C_WHITE) ? C_WHITE : C_BLACK, (t_pos){game->selected.row - 1, game->selected.col + 1}))
            mvaddnwstr((row - 1) * 5 + 5, (col + 1) * 13 + 7 + 6, CIRCLE, 1);
        else if (!is_check(&copy, (game->turn == C_WHITE) ? C_WHITE : C_BLACK, (t_pos){row - 1, col + 1}) && game->board[game->selected.row - 1][game->selected.col + 1].type && game->board[game->selected.row - 1][game->selected.col + 1].color != game->turn) {
            for (int k = 0; k < 5; k++) {
                mvchgat((game->selected.row - 1) * 5 + k + 3, (game->selected.col + 1) * 13 + 7, 13, A_BOLD, 17 - (((game->selected.row - 1) + (game->selected.col + 1)) & 1), NULL);
            }
        }
    }
    castling_info(game);
    attroff(COLOR_PAIR(12 + !((row + col) & 1)));
}
