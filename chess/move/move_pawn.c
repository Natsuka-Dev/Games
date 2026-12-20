#include <ncursesw/curses.h>

#include "../all.h"

void move_pawn_forward(t_game *game, int row, int col) { // atention a la promotion
    int color = (game->board[row][col].color == 1) ? 1 : -1;

    if (game->board[game->cursor.row][game->cursor.col].type == NONE && game->cursor.col == col && ((color == 1) ? 1 : 6) == row && game->cursor.row == (row + (2 * color))) { // possibility to double "move" forward
        game->board[game->cursor.row][game->cursor.col].color = game->turn;
        game->board[game->cursor.row][game->cursor.col].type = PAWN;
        game->board[game->selected.row][game->selected.col].type = 0;
        game->selected = (t_pos){-1, -1};
        game->turn = (game->turn) ? 0 : 1;
        game->moves++;
    }
    else if (game->board[game->cursor.row][game->cursor.col].type == NONE && game->cursor.col == col && game->cursor.row == row + color) {
        game->board[game->cursor.row][game->cursor.col].color = game->turn;
        game->board[game->cursor.row][game->cursor.col].type = PAWN;
        game->board[game->selected.row][game->selected.col].type = 0;
        game->selected = (t_pos){-1, -1};
        game->turn = (game->turn) ? 0 : 1;
        game->moves++;
    }
}

void eat_with_pawn(t_game *game, int row, int col) { // atention a la promotion
    int color = (game->board[row][col].color == 1) ? 1 : -1;
    int cursor_row = game->cursor.row;
    int cursor_col = game->cursor.col;

    if (game->board[cursor_row][cursor_col].type && game->turn != game->board[cursor_row][cursor_col].color && cursor_row == row + color && (cursor_col == col + color || cursor_col == col - color)) {
        game->board[game->cursor.row][game->cursor.col].color = game->turn;
        game->board[game->cursor.row][game->cursor.col].type = PAWN;
        game->board[game->selected.row][game->selected.col].type = 0;
        game->selected = (t_pos){-1, -1};
        game->turn = (game->turn) ? 0 : 1;
        game->moves++;
    }
}

// void promotion(t_game *game) {

// }

void move_pawn(t_game *game) {
    int row = game->selected.row;
    int col = game->selected.col;

    if (game->selected.col < 0) // add verifs
        return ;
    mvprintw(14, 140, "PAWN SELECTED");
    move_pawn_forward(game, row, col);
    eat_with_pawn(game, row, col);
    // promotion(game);
}