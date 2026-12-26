#pragma once

#include <wchar.h>
#include <stdbool.h>

/* Structures + enums */
typedef enum e_piece { NONE = 0, PAWN, KNIGHT, BISHOP, ROOK, QUEEN, KING } t_piece;
typedef enum e_color { C_WHITE = 0, C_BLACK = 1 } t_color;
typedef enum e_status { STALEMATE, CHECK, CHECKMATE, ONGOING, QUIT } t_status;

typedef struct s_cell {
    t_piece type;
    t_color color;
}           t_cell;

typedef struct s_pos {
    int row;
    int col;
} t_pos;

typedef struct s_castling {
    bool    white_short_castling;
    bool    black_short_castling;
    bool    white_long_castling;
    bool    black_long_castling;
}           t_castling;

typedef struct s_game { // en passant a rajouter
    t_cell          board[8][8];
    t_color         turn;
    t_pos           cursor;
    t_pos           selected;
    t_castling      castling;
    unsigned int    moves;
    t_pos           en_passant;
    t_status        status;
}   t_game;

/* APPROVED FUNCIONS */
void    board_display(t_game *game, wint_t key);
void    game_init(t_game *game);
void    set_colors(void);
void    display_pieces(t_game *game);
void    display_menu(t_game *game);
void    display_pawn_info(t_game *game);
int     display_rook_info(t_game *game, t_pos pos);
int     display_bishop_info(t_game *game, t_pos pos);
void    display_queen_info(t_game *game);
int     display_knight_info(t_game *game, t_pos pos);
int     display_king_info(t_game *game, t_pos pos);
void    move_cursor(t_game *game, wint_t key);
void    move_pawn(t_game *game);
void    move_all_pieces(t_game *game, wint_t key);
void    move_promotion_cursor(wint_t key, int *limit);
void    move_rook(t_game *game);
void    move_bishop(t_game *game);
void    move_queen(t_game *game);
void    move_knight(t_game *game);
void    move_king(t_game *game);
void    promotion(t_game *game);
void    cancel_castling(t_game *game);
bool    is_check(t_game *game, t_color color, t_pos pos);
void    selected(t_game *game, wint_t key);
t_pos   king_pos(t_game *game, t_color color);

/* TESTING FUNCIONS */

/* PIECES */
extern const wchar_t *EMPTY[5];
extern const wchar_t *W_PAWN[5];
extern const wchar_t *B_PAWN[5];
extern const wchar_t *W_KNIGHT[5];
extern const wchar_t *B_KNIGHT[5];
extern const wchar_t *W_BISHOP[5];
extern const wchar_t *B_BISHOP[5];
extern const wchar_t *W_ROOK[5];
extern const wchar_t *B_ROOK[5];
extern const wchar_t *W_QUEEN[5];
extern const wchar_t *B_QUEEN[5];
extern const wchar_t *W_KING[5];
extern const wchar_t *B_KING[5];
extern const wchar_t *DIGITS[40];
extern const wchar_t *CURSOR[4];
extern const wchar_t *LETTERS[3];
extern const wchar_t *TITLE[3];
extern const wchar_t **drawings[2][7];
extern const wchar_t *SMALL_SQUARE[3];
extern const wchar_t *CIRCLE;
