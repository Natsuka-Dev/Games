#include <ncursesw/curses.h>

#include "../all.h"

void move_pawn_forward(t_game *game, int row, int col) {
    t_game  copy = *game;
    int     color = (game->board[row][col].color == 1) ? 1 : -1;

    if (row + color > 7 || row + color < 0)
        return ;
    copy.board[game->cursor.row][game->cursor.col].color = (game->turn == C_WHITE) ? C_WHITE : C_BLACK;
    copy.board[game->cursor.row][game->cursor.col].type = PAWN;
    copy.board[row][col].type = NONE;
    if (!is_check(&copy, (game->turn == C_WHITE) ? C_WHITE : C_BLACK, (t_pos){-1, -1}) && game->cursor.row - color >= 0 && game->cursor.row - color <= 7 && game->board[game->cursor.row - color][game->cursor.col].type == NONE && game->board[game->cursor.row][game->cursor.col].type == NONE && game->cursor.col == col && ((color == 1) ? 1 : 6) == row && game->cursor.row == (row + (2 * color))) { // possibility to double "move" forward
        game->board[game->cursor.row][game->cursor.col].color = game->turn;
        game->board[game->cursor.row][game->cursor.col].type = PAWN;
        game->board[game->selected.row][game->selected.col].type = 0;
        game->selected = (t_pos){-1, -1};
        game->en_passant = (t_pos){-1, -1};
        game->turn = (game->turn) ? 0 : 1;
        game->moves++;
        game->en_passant.row = game->cursor.row;
        game->en_passant.col = game->cursor.col;
        return ;
    }
    if (!is_check(&copy, (game->turn == C_WHITE) ? C_WHITE : C_BLACK, (t_pos){-1, -1}) && game->board[game->cursor.row][game->cursor.col].type == NONE && game->cursor.col == col && game->cursor.row == row + color) {
        game->board[game->cursor.row][game->cursor.col].color = game->turn;
        game->board[game->cursor.row][game->cursor.col].type = PAWN;
        game->board[game->selected.row][game->selected.col].type = 0;
        game->selected = (t_pos){-1, -1};
        game->en_passant = (t_pos){-1, -1};
        game->turn = (game->turn) ? 0 : 1;
        game->moves++;
        if (!(game->cursor.row) || game->cursor.row == 7)
            promotion(game);
    }
}

void eat_with_pawn(t_game *game, int row, int col) {
    t_game  copy = *game;
    int     color = (game->board[row][col].color == 1) ? 1 : -1;
    int     cursor_row = game->cursor.row;
    int     cursor_col = game->cursor.col;

    if (row + color > 7 || row + color < 0)
        return ;
    copy.board[row + color][(col + color == game->cursor.col) ? col + color : col - color].color = (game->turn == C_WHITE) ? C_WHITE : C_BLACK;
    copy.board[row + color][(col + color == game->cursor.col) ? col + color : col - color].type = PAWN;
    copy.board[row][col].type = NONE;
    if (!is_check(&copy, (game->turn == C_WHITE) ? C_WHITE : C_BLACK, (t_pos){-1, -1}) && game->board[cursor_row][cursor_col].type && game->turn != game->board[cursor_row][cursor_col].color && cursor_row == row + color && (cursor_col == col + color || cursor_col == col - color)) {
        game->board[game->cursor.row][game->cursor.col].color = game->turn;
        game->board[game->cursor.row][game->cursor.col].type = PAWN;
        game->board[game->selected.row][game->selected.col].type = 0;
        game->selected = (t_pos){-1, -1};
        game->en_passant = (t_pos){-1, -1};
        game->turn = (game->turn) ? 0 : 1;
        game->moves++;
        if (!(game->cursor.row) || game->cursor.row == 7)
            promotion(game);
    }
    cancel_castling(game);
}

void promotion(t_game *game) {
    wint_t  key = 0;
    wchar_t row = game->cursor.row;
    wchar_t col = game->cursor.col;
    wchar_t pieces[4] = {QUEEN, ROOK, BISHOP, KNIGHT};
    int     limit = 0;

    while (key != ' ') {
        erase();
        display_menu(game);
        attron(COLOR_PAIR(9));
        for (int z = 0; z < 5; z++) {
            mvaddnwstr(37 + z, 122 + (0 * 13) + 0, drawings[game->board[row][col].color][QUEEN][z], 13);
            mvaddnwstr(37 + z, 122 + (1 * 13) + 1, drawings[game->board[row][col].color][ROOK][z], 13);
            mvaddnwstr(37 + z, 122 + (2 * 13) + 2, drawings[game->board[row][col].color][BISHOP][z], 13);
            mvaddnwstr(37 + z, 122 + (3 * 13) + 3, drawings[game->board[row][col].color][KNIGHT][z], 13);
        }
        move_promotion_cursor(key, &limit);
        display_pieces(game);
        attroff(COLOR_PAIR(9));
        refresh();
        key = getch();
        if (key == 'Q') {
            game->status = QUIT;
            erase();
            endwin();
            refresh();
            break ;
        }
    }
    game->board[row][col].type = pieces[limit];
    erase();
    refresh();
}

void en_passant(t_game *game) {
    t_game  copy = *game;
    int     row = game->selected.row;
    int     col = game->selected.col;
    int     color = (game->board[row][col].color == 1) ? 1 : -1;

    if (row + color > 7 || row + color < 0 || col + color > 7 || col + color < 0 || game->en_passant.col < 0)
        return ;
    copy.board[game->en_passant.row + color][game->en_passant.col].color = (game->turn == C_WHITE) ? C_WHITE : C_BLACK;
    copy.board[game->en_passant.row + color][game->en_passant.col].type = PAWN;
    copy.board[row][col].type = NONE;
    copy.board[game->en_passant.row][game->en_passant.col].type = NONE;
    if (!is_check(&copy, (game->turn == C_WHITE) ? C_WHITE : C_BLACK, (t_pos){-1, -1}) && game->cursor.col == game->en_passant.col && game->cursor.row == game->en_passant.row + color && row == game->en_passant.row && col == game->en_passant.col + 1) {
        game->board[game->cursor.row][game->cursor.col].color = game->turn;
        game->board[game->cursor.row][game->cursor.col].type = PAWN;
        game->board[game->selected.row][game->selected.col].type = 0;
        game->board[game->en_passant.row][game->en_passant.col].type = 0;
        game->selected = (t_pos){-1, -1};
        game->en_passant = (t_pos){-1, -1};
        game->turn = (game->turn) ? 0 : 1;
        game->moves++;
    }
    copy = *game;
    copy.board[game->en_passant.row - color][game->en_passant.col].color = (game->turn == C_WHITE) ? C_WHITE : C_BLACK;
    copy.board[game->en_passant.row - color][game->en_passant.col].type = PAWN;
    copy.board[row][col].type = NONE;
    copy.board[game->en_passant.row][game->en_passant.col].type = NONE;
    if (!is_check(&copy, (game->turn == C_WHITE) ? C_WHITE : C_BLACK, (t_pos){-1, -1}) && game->cursor.col == game->en_passant.col && game->cursor.row == game->en_passant.row + color && row == game->en_passant.row && col == game->en_passant.col - 1) {
        game->board[game->cursor.row][game->cursor.col].color = game->turn;
        game->board[game->cursor.row][game->cursor.col].type = PAWN;
        game->board[game->selected.row][game->selected.col].type = 0;
        game->board[game->en_passant.row][game->en_passant.col].type = 0;
        game->selected = (t_pos){-1, -1};
        game->en_passant = (t_pos){-1, -1};
        game->turn = (game->turn) ? 0 : 1;
        game->moves++;
    }
}

void move_pawn(t_game *game) {
    int row = game->selected.row;
    int col = game->selected.col;

    if (row < 0 || col < 0 || game->board[row][col].type != PAWN) // add verifs
        return ;
    cancel_castling(game);
    move_pawn_forward(game, row, col);
    eat_with_pawn(game, row, col);
    if (game->selected.col >= 0)
        en_passant(game);
}
