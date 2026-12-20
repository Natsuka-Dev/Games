#include <ncursesw/curses.h>
#include <wchar.h>

#include "../all.h"

void switch_color_manually_delete_me(t_game *game, wint_t key) {
    if (key == '3') {
        if (game->turn == 0)
            game->turn = 1;
        else
            game->turn = 0;
    }
}

void init_pieces(t_game *game) {
    const t_piece pieces[8] = { ROOK, KNIGHT, BISHOP, QUEEN, KING, BISHOP, KNIGHT, ROOK };

    for (int i = 0; i < 8; i++) {
        for (int k = 0; k < 8; k++) {
            if (i == 0 || i == 7)
                game->board[i][k].type = pieces[k];
            else if (i == 1 || i == 6)
                game->board[i][k].type = PAWN;
            else
                game->board[i][k].type = NONE;
            game->board[i][k].color = (i < 2) ? C_BLACK : C_WHITE;
        }
    }
}

void game_init(t_game *game) {
    init_pieces(game);
    game->turn = C_WHITE;
    game->cursor = (t_pos){0, 0};
    game->selected = (t_pos){-1, -1}; // nothing selected yet
    game->castling = (t_castling){true, true, true, true};
    game->moves = 0;
    game->en_passant = (t_pos){-1, -1}; // initialising en passant
    game->status = ONGOING;
}

void board_display(t_game *game, wint_t key) {
    switch_color_manually_delete_me(game, key); // delete me later
    selected(game, key);
    move_all_pieces(game, key);
    display_menu();
    display_pieces(game);
    move_cursor(game, key);
    display_pawn_circles(game);
    game_infos(game);
    refresh();
}
