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
        if (!(game->cursor.row) || game->cursor.row == 7)
        promotion(game);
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
        if (!(game->cursor.row) || game->cursor.row == 7)
            promotion(game);
    }
}

void promotion(t_game *game) {
    mvprintw(42, 110, "TEST");
    mvprintw(42, 115, "TEsT");
    mvprintw(42, 140, "TEST");
    mvprintw(42, 160, "TEsT");
    mvprintw(42, 165, "TEST");
    mvprintw(42, 170, "TEsT");
    mvprintw(42, 175, "TEST");
    mvprintw(42, 180, "TEsT");
    erase();
    board_display(game, 'Q');
    refresh();
    mvprintw(42, 110, "TEST"); // 111 MIN
    mvprintw(42, 115, "TEsT");
    mvprintw(42, 140, "TEST");
    mvprintw(42, 160, "TEsT"); // 141 middle
    mvprintw(42, 165, "TEST");
    mvprintw(42, 170, "TEsT");
    mvprintw(42, 175, "TEST");
    mvprintw(42, 180, "TEsT"); // 181 MAX
    // curseur disparu + interface a droite pour choisir ce que on veut
}

void move_pawn(t_game *game) {
    int row = game->selected.row;
    int col = game->selected.col;

    if (game->selected.col < 0) // add verifs
        return ;
    mvprintw(14, 140, "PAWN SELECTED");
    move_pawn_forward(game, row, col);
    eat_with_pawn(game, row, col);
}
