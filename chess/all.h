#include <wchar.h>

#pragma once

typedef struct s_board {
    bool is_free;
    int color;
    const wchar_t **piece;
}   t_board;

t_board **board_creation(void);
void    set_colors(void);
void    board_display(t_board **chessboard);
void move_board(wint_t key, unsigned int *pos);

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
