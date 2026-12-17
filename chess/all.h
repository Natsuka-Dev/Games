#include <wchar.h>
#include <stdbool.h>

#ifndef ALL_H
# define ALL_H

// typedef struct s_square {
//     bool is_free;
//     wchar_t piece;
//     wchar_t **board;
// }   t_square;

typedef struct s_board {
    bool is_free;
    wchar_t piece;
}   t_board;

t_board **board_creation(void);
void    set_colors(void);
void    board_display(t_board **chessboard);

#endif
