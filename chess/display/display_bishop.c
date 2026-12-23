#include <ncursesw/curses.h>

#include "../all.h"

void display_bishop_info(t_game *game) {
    int row = game->selected.row;
    int col = game->selected.col;
    const int sign[2] = {1, -1};

    if (row < 0 || col < 0 || !(game->board[row][col].type == BISHOP)) // nothing selected
        return ;
        attron(COLOR_PAIR(12 + !((row + col) & 1)));
        
        for (int a = 0; a < 2; a++) {
            for (int b = 0; b < 2; b++) {
                for (int i = 1; i < 8; i++) { // diagonal bottom right
                    if (game->selected.row + sign[a] * i > 7 || game->selected.row + sign[a] * i < 0 || game->selected.col + sign[b] * i > 7 || game->selected.col + sign[b] * i < 0 || (game->board[game->selected.row + sign[a] * i][game->selected.col + sign[b] * i].type && game->board[game->selected.row + sign[a] * i][game->selected.col + sign[b] * i].color == game->turn))
                        break ;
                    if (!game->board[game->selected.row + sign[a] * i][game->selected.col + sign[b] * i].type)
                        mvaddnwstr((row + sign[a] * i) * 5 + 2, (col + sign[b] * i) * 13 + 7 + 6, CIRCLE, 1);
                    else if (game->board[game->selected.row + sign[a] * i][game->selected.col + sign[b] * i].type) {
                        for (int k = 0; k < 4; k++)
                        mvaddwstr(((game->selected.row + sign[a] * i) * 5 + ((k > 1) ? 4 : 0)), (game->selected.col + sign[b] * i) * 13 + 7 + ((k & 1) ? 12 : 0), IN_DANGER[k]);
                        break ;
                    }
                }            
            }
        }
        attroff(COLOR_PAIR(12 + !((row + col) & 1)));
    }
