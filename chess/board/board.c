#include <stdlib.h>
#include <ncursesw/curses.h>

#include "../all.h"

#define WHITE_PAWN L'♙'
#define WHITE_KNIGHT L'♘'
#define WHITE_BISHOP L'♗'
#define WHITE_ROOK L'♖'
#define WHITE_QUEEN L'♕'
#define WHITE_KING L'♔'
#define BLACK_PAWN L'♟'
#define BLACK_KNIGHT L'♞'
#define BLACK_BISHOP L'♝'
#define BLACK_ROOK L'♜'
#define BLACK_QUEEN L'♛'
#define BLACK_KING L'♚'
#define EMPTY L' '

void init_pieces(t_board **chessboard) {
    for (int i = 1; i < 7; i++) {
        for (int k = 0; k < 8; k++) {
            if (i == 1) {
                chessboard[i][k].piece = BLACK_PAWN;
                chessboard[i][k].is_free = false;
            }
            else if (i == 6) {
                chessboard[i][k].piece = WHITE_PAWN;
                chessboard[i][k].is_free = false;   
            }
            else {
            chessboard[i][k].piece = EMPTY;
            chessboard[i][k].is_free = true;                
            }
        }
    }
    for (int m = 0; m < 8; m++) {
        chessboard[0][m].is_free = false;
        chessboard[7][m].is_free = false;
    }
    chessboard[0][0].piece = BLACK_ROOK;
    chessboard[0][1].piece = BLACK_KNIGHT;
    chessboard[0][2].piece = BLACK_BISHOP;
    chessboard[0][3].piece = BLACK_QUEEN;
    chessboard[0][4].piece = BLACK_KING;
    chessboard[0][5].piece = BLACK_BISHOP;
    chessboard[0][6].piece = BLACK_KNIGHT;
    chessboard[0][7].piece = BLACK_ROOK;

    chessboard[7][0].piece = WHITE_ROOK;
    chessboard[7][1].piece = WHITE_KNIGHT;
    chessboard[7][2].piece = WHITE_BISHOP;
    chessboard[7][3].piece = WHITE_QUEEN;
    chessboard[7][4].piece = WHITE_KING;
    chessboard[7][5].piece = WHITE_BISHOP;
    chessboard[7][6].piece = WHITE_KNIGHT;
    chessboard[7][7].piece = WHITE_ROOK;
}

t_board **board_creation(void) {
    t_board **chessboard;

    chessboard = malloc(8 * sizeof(t_board *));
    if (!chessboard)
        return (0);
    for (int i = 0; i < 8; i++) {
        chessboard[i] = malloc(8 * sizeof(t_board));
        if (!chessboard[i])
            return (0);
    }
    init_pieces(chessboard);
    return (chessboard);
} // MISSING iNFOS IN STRUCTURE

void board_display(t_board **chessboard) {
    char digit = '8';
    for (int k = 0; k < 8; k++) {
        addch(digit--);
        addch(' ');
        // addwstr(L"♔");
        for (int i = 0; i < 8; i++) {
            addnwstr(&chessboard[k][i].piece, 1);
        }
        addstr("\n");
    }
    addstr("  a b c d e f g h\n");
}
