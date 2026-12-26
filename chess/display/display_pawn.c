#include <ncursesw/curses.h>

#include "../all.h"

void display_pawn_circles(t_game *game) { // pion
    int row = game->selected.row;
    int col = game->selected.col;
    int color = (game->board[row][col].color == C_WHITE) ? -1 : 1;
    t_game  copy = *game;

    if (!(row + (1 * color) > 7) && !(row + (1 * color)< 0)) {
        copy.board[row + color][col].color = (game->turn == C_WHITE) ? C_WHITE : C_BLACK;
        copy.board[row + color][col].type = PAWN;
        copy.board[row][col].type = NONE;
        if (!is_check(&copy, (game->turn == C_WHITE) ? C_WHITE : C_BLACK, (t_pos){-1, -1}) && !(game->board[row + 1 - ((game->turn == C_BLACK) ? 0 : 2)][col].type)) { // is the next box free
            attron(COLOR_PAIR(12 + ((row + col) & 1)));
            mvaddnwstr((row + color) * 5 + 5, col * 13 + 7 + 6, CIRCLE, 1);
            attroff(COLOR_PAIR(12 + ((row + col) & 1)));
        }
    }
    copy = *game;
    if (!(row + (2 * color) > 7) && !(row + (2 * color) < 0)) {
        copy.board[row + (2 * color)][col].color = (game->turn == C_WHITE) ? C_WHITE : C_BLACK;
        copy.board[row + (2 * color)][col].type = PAWN;
        copy.board[row][col].type = NONE;
        if (!is_check(&copy, (game->turn == C_WHITE) ? C_WHITE : C_BLACK, (t_pos){-1, -1}) && (game->selected.row == (6 - ((color == 1) ? 5 : 0))) && !(game->board[row + 2 - ((color == 1) ? 0 : 4)][col].type)) { // Did the pawn move + is the box2 free
            attron(COLOR_PAIR(12 + !((row + col) & 1)));
            mvaddnwstr((row +  2 * color) * 5 + 5, col * 13 + 7 + 6, CIRCLE, 1);
            attroff(COLOR_PAIR(12 + !((row + col) & 1)));
        }
    }
    copy = *game;
    if (!(row + (1 * color) > 7) && !(row + (1 * color)< 0) && (col + 1) < 8) {
        copy.board[row + color][col + 1].color = (game->turn == C_WHITE) ? C_WHITE : C_BLACK;
        copy.board[row + color][col + 1].type = PAWN;
        copy.board[row][col].type = NONE;
        if (!is_check(&copy, (game->turn == C_WHITE) ? C_WHITE : C_BLACK, (t_pos){-1, -1}) && game->selected.row == game->en_passant.row && game->selected.col == game->en_passant.col - 1) {
            attron(COLOR_PAIR(12 + ((game->en_passant.row + game->en_passant.col) & 1)));
            mvaddnwstr((row + color) * 5 + 5, (col + 1) * 13 + 7 + 6, CIRCLE, 1);
            attroff(COLOR_PAIR(12 + ((game->en_passant.row + game->en_passant.col) & 1)));
        }
    }
    copy = *game;
    if (col - 1 >= 0) {
        copy.board[row + color][col - 1].color = (game->turn == C_WHITE) ? C_WHITE : C_BLACK;
        copy.board[row + color][col - 1].type = PAWN;
        copy.board[row][col].type = NONE;
        if (!is_check(&copy, (game->turn == C_WHITE) ? C_WHITE : C_BLACK, (t_pos){-1, -1}) && game->selected.row == game->en_passant.row && game->selected.col == game->en_passant.col + 1) {
            attron(COLOR_PAIR(12 + ((game->en_passant.row + game->en_passant.col) & 1)));
            mvaddnwstr((row + color) * 5 + 5, (col - 1) * 13 + 7 + 6, CIRCLE, 1);
            attroff(COLOR_PAIR(12 + ((game->en_passant.row + game->en_passant.col) & 1)));
        }
    }
}

void display_pawn_in_danger(t_game *game) {
    int     row = game->selected.row;
    int     col = game->selected.col;
    int     color = (game->board[row][col].color == C_WHITE) ? -1 : 1;
    t_game  copy = *game;

    if (row + color >= 0 && row + color < 8 && col - 1 >= 0) {
        copy.board[row + color][col - 1].color = (game->turn == C_WHITE) ? C_WHITE : C_BLACK;
        copy.board[row + color][col - 1].type = PAWN;
        copy.board[row][col].type = NONE;
        if (!is_check(&copy, (game->turn == C_WHITE) ? C_WHITE : C_BLACK, (t_pos){-1, -1}) && game->selected.col - 1 >= 0 && game->board[game->selected.row + color][game->selected.col - 1].type && game->board[game->selected.row + color][game->selected.col - 1].color != game->turn) { // Can the pawn eat another piece (to the left)
            for (int i = 0; i < 5; i++)
            mvchgat((row + color) * 5 + i + 3, (col - 1) * 13 + 7, 13, A_BOLD, 17 - ((row + color + col - 1) & 1), NULL);
        }
    }
    copy = *game;
    if (row + color >= 0 && row + color < 8 && col + 1 < 8) {
        copy.board[row + color][col + 1].color = (game->turn == C_WHITE) ? C_WHITE : C_BLACK;
        copy.board[row + color][col + 1].type = PAWN;
        copy.board[row][col].type = NONE;
        if (!is_check(&copy, (game->turn == C_WHITE) ? C_WHITE : C_BLACK, (t_pos){-1, -1}) && game->selected.col + 1 < 8 && game->board[game->selected.row + color][game->selected.col + 1].type && game->board[game->selected.row + color][game->selected.col + 1].color != game->turn) { // Can the pawn eat another piece (to the right)
            for (int i = 0; i < 5; i++)
            mvchgat((row + color) * 5 + i + 3, (col + 1) * 13 + 7, 13, A_BOLD, 17 - ((row + color + col + 1) & 1), NULL);
        }
    }
    if (!is_check(&copy, (game->turn == C_WHITE) ? C_WHITE : C_BLACK, (t_pos){-1, -1}) && (game->en_passant.col == game->selected.col + 1 || game->en_passant.col == game->selected.col - 1) && game->en_passant.row == game->selected.row) {
        for (int k = 0; k < 5; k++) {
            mvchgat((game->en_passant.row) * 5 + k + 3, (game->en_passant.col) * 13 + 7, 13, A_BOLD, 17 - (((game->en_passant.row) + (game->en_passant.col)) & 1), NULL);
        }
    }
}

void display_pawn_info(t_game *game) {
    int row = game->selected.row;
    int col = game->selected.col;
    if (row < 0 || col < 0 || !(game->board[row][col].type == PAWN)) // nothing selected
        return ;
    display_pawn_circles(game);
    display_pawn_in_danger(game);
}
