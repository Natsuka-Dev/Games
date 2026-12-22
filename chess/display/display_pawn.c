#include <ncursesw/curses.h>

#include "../all.h"

void display_pawn_circles(t_game *game) { // pion
    int row = game->selected.row;
    int col = game->selected.col;
    int color = (game->board[row][col].color == C_WHITE) ? -1 : 1;

    if (row < 0 || col < 0 || !(game->board[row][col].type == PAWN)) // nothing selected
        return ;
    if (!(game->board[row + 1 - ((game->turn == C_BLACK) ? 0 : 2)][col].type)) { // is the next box free
        attron(COLOR_PAIR(12 + ((row + col) & 1)));
        mvaddnwstr((row + color) * 5 + 2, col * 13 + 7 + 6, CIRCLE, 1);
        attroff(COLOR_PAIR(12 + ((row + col) & 1)));
        if ((game->selected.row == (6 - ((color == 1) ? 5 : 0))) && !(game->board[row + 2 - ((color == 1) ? 0 : 4)][col].type)) { // Did the pawn move + is the box2 free
            attron(COLOR_PAIR(12 + !((row + col) & 1)));
            mvaddnwstr((row +  2 * color) * 5 + 2, col * 13 + 7 + 6, CIRCLE, 1);
            attroff(COLOR_PAIR(12 + !((row + col) & 1)));
        }
    }
    if (game->selected.row == game->en_passant.row && game->selected.col == game->en_passant.col - 1) {
        attron(COLOR_PAIR(12 + ((game->en_passant.row + game->en_passant.col) & 1)));
        mvaddnwstr((row + color) * 5 + 2, (col + 1) * 13 + 7 + 6, CIRCLE, 1);
        attroff(COLOR_PAIR(12 + ((game->en_passant.row + game->en_passant.col) & 1)));
    }
    if (game->selected.row == game->en_passant.row && game->selected.col == game->en_passant.col + 1) {
        attron(COLOR_PAIR(12 + ((game->en_passant.row + game->en_passant.col) & 1)));
        mvaddnwstr((row + color) * 5 + 2, (col - 1) * 13 + 7 + 6, CIRCLE, 1);
        attroff(COLOR_PAIR(12 + ((game->en_passant.row + game->en_passant.col) & 1)));
    } // + carré
}

void diplay_pawn_in_danger(t_game *game) {
    int row = game->selected.row;
    int col = game->selected.col;
    int color = (game->board[row][col].color == C_WHITE) ? -1 : 1;

    if (row < 0 || col < 0 || !(game->board[row][col].type == PAWN)) // nothing selected
        return ;
    if (game->selected.col - 1 >= 0 && game->board[game->selected.row + color][game->selected.col - 1].type && game->board[game->selected.row + color][game->selected.col - 1].color != game->turn) { // Can the pawn eat another piece (to the left)
        attron(COLOR_PAIR(12 + !((game->selected.row + game->selected.col) & 1)));
        for (int i = 0; i < 4; i++)
            mvaddwstr((game->selected.row + color) * 5 + ((i < 2) ? 0 : 4), (game->selected.col - 1) * 13 + 7 + ((i & 1) ? 12 : 0), IN_DANGER[i]);
        attroff(COLOR_PAIR(12 + !((game->selected.row + game->selected.col) & 1)));
    }
    if (game->selected.col + 1 < 8 && game->board[game->selected.row + color][game->selected.col + 1].type && game->board[game->selected.row + color][game->selected.col + 1].color != game->turn) { // Can the pawn eat another piece (to the right)
        attron(COLOR_PAIR(12 + !((game->selected.row + game->selected.col) & 1)));
        for (int i = 0; i < 4; i++)
            mvaddwstr((game->selected.row + color) * 5 + ((i < 2) ? 0 : 4), (game->selected.col + 1) * 13 + 7 + ((i & 1) ? 12 : 0), IN_DANGER[i]);
        attroff(COLOR_PAIR(12 + !((game->selected.row + game->selected.col) & 1)));
    }
}

void display_pawn_info(t_game *game) {
    display_pawn_circles(game);
    diplay_pawn_in_danger(game);
}
