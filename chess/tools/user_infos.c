#include <ncursesw/curses.h>
 #include <string.h>

#include "../all.h"

void user_infos(t_game *game) {
    char *pieces[7] = { "NONE", "PAWN", "KNIGHT", "BISHOP", "ROOK", "QUEEN", "KING" };
    char *color[3] = { "WHITE", "BLACK" };
    mvprintw(8, 123, "CURSOR      SELECTED");
    mvprintw(10, 123, "row -> %d    row -> %d", game->cursor.row, game->selected.row);
    mvprintw(11, 123, "col -> %d    col -> %d", game->cursor.col, game->selected.col);
    mvprintw(13, 123, "Moves: %d", game->moves);
    mvprintw(14, 123, "Piece: %s", pieces[game->board[game->cursor.row][game->cursor.col].type]);
    mvprintw(15, 123, "Color: %s", !strcmp((pieces[game->board[game->cursor.row][game->cursor.col].type]), "NONE") ? "NONE" : color[game->board[game->cursor.row][game->cursor.col].color]);
}

/*

typedef enum e_piece { NONE = 0, PAWN, KNIGHT, BISHOP, ROOK, QUEEN, KING } t_piece;
typedef enum e_color { C_WHITE = 0, C_BLACK = 1 } t_color;
typedef enum e_status { STALEMATE, CHECK, CHACKMATE, ONGOING } t_status;

typedef struct s_cell {
    t_piece type;
    t_color color;
}           t_cell;

typedef struct s_pos {
    int col;
    int row;
} t_pos;

typedef struct s_castling {
    bool    white_short_castling;
    bool    black_short_castling;
    bool    white_long_castling;
    bool    black_long_castling;
}           t_castling;

typedef struct s_game { // en passant a rajouter
    t_cell      board[8][8];
    t_color     turn;
    t_pos       cursor;
    t_pos       selected;
    t_castling castling;
    unsigned int number_of_moves;
    t_pos    en_passant;
    t_status status;
}   t_game;
   
*/
