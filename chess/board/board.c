#include <stdlib.h>
#include <ncursesw/curses.h>
#include <stdbool.h>

#include "../all.h"

#define ROWS 5
#define COLS 13

static const wchar_t **drawings[2][7] = {
    { EMPTY, W_PAWN, W_KNIGHT, W_BISHOP, W_ROOK, W_QUEEN, W_KING },
    { EMPTY, B_PAWN, B_KNIGHT, B_BISHOP, B_ROOK, B_QUEEN, B_KING },
};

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
void move_board(t_game *game, wint_t key) {
    t_pos *pos = &game->cursor;

    if (key == KEY_RIGHT && pos->col < 7)
        pos->col += 1;
    else if (key == KEY_LEFT && pos->col)
        pos->col -= 1;
    else if (key == KEY_UP && pos->row)
        pos->row -= 1;
    else if (key == KEY_DOWN && pos->row < 7)
        pos->row += 1;
    for (int z = 0; z < 4; z++) {
        attron(COLOR_PAIR(5 + ((pos->col + pos->row) & 1)));
        mvaddnwstr(pos->row * ROWS + (z / 2) * (ROWS - 1),
                   pos->col * COLS + (z % 2) * (COLS - 1) + 7, CURSOR[z], 1);
        attroff(COLOR_PAIR(5 + ((pos->col + pos->row) & 1)));
    }
}

void board_display(t_game *game, wint_t key) {
    unsigned int    x = 0;
    unsigned int    y = 0;
    unsigned int    count = 0;

    // if (key == KEY_UP || key == KEY_DOWN || key == KEY_LEFT || key == KEY_RIGHT)
    //     game->moves++;
    for (int p = 0; p < 40; p++) { /* Digits (left side) */
        attron(COLOR_PAIR(7));
        mvaddwstr(p, 0, DIGITS[p]);
        attroff(COLOR_PAIR(7));
    }
    for (int k = 0; k < 8; k++) { /* All of the pieces */
        for (int i = 0; i < 8; i++) {
            for (int z = 0; z < 5; z++) {
                y = k * 5 + z;
                x = i * 13 + 7;
                attron(COLOR_PAIR((count & 1) + ((game->board[k][i].color == C_BLACK) * 2) + 1) | A_BOLD);
                mvaddnwstr(y, x, drawings[game->board[k][i].color][game->board[k][i].type][z], 13);
                attroff(COLOR_PAIR((count & 1) + ((game->board[k][i].color == C_BLACK) * 2) + 1) | A_BOLD);
            }
            count++;
        }
        count++;
    }
    for (int q = 0; q < 3; q++) { /* Letters (bottom) */
        attron(COLOR_PAIR(7));
        mvaddwstr(q + 40, 0, LETTERS[q]);
        attroff(COLOR_PAIR(7));
    }
    for (int h = 0; h < 3; h++) { /* EPICHESS */
        attron(COLOR_PAIR(7));
        mvaddwstr(4 + h, 124, TITLE[h]);
        attroff(COLOR_PAIR(7));
    }
    move_board(game, key);
    user_infos(game);
}

