#include <ncursesw/curses.h>

#include "../all.h"

void display_king_info(t_game *game) {
    int row = game->selected.row;
    int col = game->selected.col;

    if (row < 0 || col < 0 || !(game->board[row][col].type == KING)) // nothing selected
        return ;
    attron(COLOR_PAIR(12 + ((row + col) & 1)));
    if (!game->board[game->selected.row + 1][game->selected.col].type)
        mvaddnwstr((row + 1) * 5 + 2, (col) * 13 + 7 + 6, CIRCLE, 1);
    if (!game->board[game->selected.row - 1][game->selected.col].type)
        mvaddnwstr((row - 1) * 5 + 2, (col) * 13 + 7 + 6, CIRCLE, 1);
    if (!game->board[game->selected.row][game->selected.col + 1].type)
        mvaddnwstr((row) * 5 + 2, (col + 1) * 13 + 7 + 6, CIRCLE, 1);
    if (!game->board[game->selected.row][game->selected.col - 1].type)
        mvaddnwstr((row) * 5 + 2, (col - 1) * 13 + 7 + 6, CIRCLE, 1);
    attron(COLOR_PAIR(12 + ((row + col) & 1)));
    attron(COLOR_PAIR(12 + !((row + col) & 1)));
    if (!game->board[game->selected.row + 1][game->selected.col + 1].type)
        mvaddnwstr((row + 1) * 5 + 2, (col + 1) * 13 + 7 + 6, CIRCLE, 1);
    if (!game->board[game->selected.row - 1][game->selected.col - 1].type)
        mvaddnwstr((row - 1) * 5 + 2, (col - 1) * 13 + 7 + 6, CIRCLE, 1);
    if (!game->board[game->selected.row + 1][game->selected.col - 1].type)
        mvaddnwstr((row + 1) * 5 + 2, (col - 1) * 13 + 7 + 6, CIRCLE, 1);
    if (!game->board[game->selected.row - 1][game->selected.col + 1].type)
        mvaddnwstr((row - 1) * 5 + 2, (col + 1) * 13 + 7 + 6, CIRCLE, 1);
    attroff(COLOR_PAIR(12 + !((row + col) & 1)));
}
