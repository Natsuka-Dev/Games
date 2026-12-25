#include <ncursesw/curses.h>

#include "../all.h"

static void display_rook_info_under_check(t_game *game) {
    int     row = game->selected.row;
    int     col = game->selected.col;
    t_pos   king = king_pos(game, (game->turn == C_WHITE) ? C_WHITE : C_BLACK);

    for (int i = 1; i < 8; i++) { // going down
        attron(COLOR_PAIR(12 + !((row + col + i) & 1)));
        t_game  copy = *game;
        if (row + i > 7)
            break ;
        copy.board[row + i][col].type = ROOK;
        copy.board[row + i][col].color = (game->turn == C_WHITE) ? C_WHITE : C_BLACK;
        copy.board[row][col].type = NONE;
        if (!is_check(&copy, (game->turn == C_WHITE) ? C_WHITE : C_BLACK, king) && game->board[game->selected.row + i][game->selected.col].type && game->board[game->selected.row + i][game->selected.col].color != game->turn) {
            for (int k = 0; k < 5; k++)
                mvchgat((game->selected.row + i) * 5 + k + 3, (game->selected.col) * 13 + 7, 13, A_BOLD, 17 - (((game->selected.row + i) + (game->selected.col)) & 1), NULL);
            break ;
        }
        if (row + i > 7 || game->board[row + i][col].type)
            break ;
        if (!is_check(&copy, (game->turn == C_WHITE) ? C_WHITE : C_BLACK, king))
            mvaddnwstr((row + i) * 5 + 5, col * 13 + 7 + 6, CIRCLE, 1);
        attroff(COLOR_PAIR(12 + !((row + col + i) & 1)));
    }
    for (int i = 1; i < 8; i++) { // going up
        attron(COLOR_PAIR(12 + !((row + col - i) & 1)));
        t_game  copy = *game;
        if (row - i < 0)
            break ;
        copy.board[row - i][col].type = ROOK;
        copy.board[row - i][col].color = (game->turn == C_WHITE) ? C_WHITE : C_BLACK;
        copy.board[row][col].type = NONE;
        if (!is_check(&copy, (game->turn == C_WHITE) ? C_WHITE : C_BLACK, king) && game->board[game->selected.row - i][game->selected.col].type && game->board[game->selected.row - i][game->selected.col].color != game->turn) {
            for (int k = 0; k < 5; k++)
                mvchgat((game->selected.row - i) * 5 + k + 3, (game->selected.col) * 13 + 7, 13, A_BOLD, 17 - (((game->selected.row - i) + (game->selected.col)) & 1), NULL);
            break ;
        }
        if (row - i < 0 || game->board[row - i][col].type)
            break ;
        if (!is_check(&copy, (game->turn == C_WHITE) ? C_WHITE : C_BLACK, king))
            mvaddnwstr((row - i) * 5 + 5, col * 13 + 7 + 6, CIRCLE, 1);
        attroff(COLOR_PAIR(12 + !((row + col - i) & 1)));
    }
    for (int i = 1; i < 8; i++) { // going right
        attron(COLOR_PAIR(12 + !((row + col + i) & 1)));
        t_game  copy = *game;
        if (col + i > 7)
            break ;
        copy.board[row][col + i].type = ROOK;
        copy.board[row][col + i].color = (game->turn == C_WHITE) ? C_WHITE : C_BLACK;
        copy.board[row][col].type = NONE;
        if (!is_check(&copy, (game->turn == C_WHITE) ? C_WHITE : C_BLACK, king) && game->board[game->selected.row][game->selected.col + i].type && game->board[game->selected.row][game->selected.col + i].color != game->turn) {
            for (int k = 0; k < 5; k++)
                mvchgat((game->selected.row) * 5 + k + 3, (game->selected.col + i) * 13 + 7, 13, A_BOLD, 17 - (((game->selected.row) + (game->selected.col + i)) & 1), NULL);
            break ;
        }
        if (game->board[row][col + i].type)
            break ;
        if (!is_check(&copy, (game->turn == C_WHITE) ? C_WHITE : C_BLACK, king))
            mvaddnwstr((row) * 5 + 5, (col + i) * 13 + 7 + 6, CIRCLE, 1);
        attroff(COLOR_PAIR(12 + !((row + col + i) & 1)));
    }
    for (int i = 1; i < 8; i++) { // going left
        attron(COLOR_PAIR(12 + !((row + col + i) & 1)));
        t_game  copy = *game;
        if (col - i < 0)
            break ;
        copy.board[row][col - i].type = ROOK;
        copy.board[row][col - i].color = (game->turn == C_WHITE) ? C_WHITE : C_BLACK;
        copy.board[row][col].type = NONE;
        if (!is_check(&copy, (game->turn == C_WHITE) ? C_WHITE : C_BLACK, king) && game->board[game->selected.row][game->selected.col - i].type && game->board[game->selected.row][game->selected.col - i].color != game->turn) {
            for (int k = 0; k < 5; k++)
                mvchgat((game->selected.row) * 5 + k + 3, (game->selected.col - i) * 13 + 7, 13, A_BOLD, 17 - (((game->selected.row) + (game->selected.col - i)) & 1), NULL);
            break ;
        }
        if (game->board[row][col - i].type)
            break ;
        if (!is_check(&copy, (game->turn == C_WHITE) ? C_WHITE : C_BLACK, king))
            mvaddnwstr((row) * 5 + 5, (col - i) * 13 + 7 + 6, CIRCLE, 1);
        attroff(COLOR_PAIR(12 + !((row + col - i) & 1)));
    }
}

void display_rook_info(t_game *game) {
    int     row = game->selected.row;
    int     col = game->selected.col;
    t_pos   king = king_pos(game, (game->turn == C_WHITE) ? C_WHITE : C_BLACK);

    if (row < 0 || col < 0 || !(game->board[row][col].type == ROOK)) // nothing selected
        return ;
    if (game->status == CHECK) {
        display_rook_info_under_check(game);
        return ;
    }
    for (int i = 1; i < 8; i++) { // going down
        attron(COLOR_PAIR(12 + !((row + col + i) & 1)));
        t_game  copy = *game;
        if (row + i > 7)
            break ;
        copy.board[row + i][col].type = ROOK;
        copy.board[row + i][col].color = (game->turn == C_WHITE) ? C_WHITE : C_BLACK;
        copy.board[row][col].type = NONE;
        if (is_check(&copy, (game->turn == C_WHITE) ? C_WHITE : C_BLACK, king) || game->selected.row + i > 7 || (game->board[game->selected.row + i][game->selected.col].type && game->board[game->selected.row + i][game->selected.col].color == game->turn))
            break ;
        if (game->board[game->selected.row + i][game->selected.col].type && game->board[game->selected.row + i][game->selected.col].color != game->turn) {
            for (int k = 0; k < 5; k++) {
                mvchgat((game->selected.row + i) * 5 + k + 3, (game->selected.col) * 13 + 7, 13, A_BOLD, 17 - (((game->selected.row + i) + (game->selected.col)) & 1), NULL);
            }
            break ;
        }
        mvaddnwstr((row + i) * 5 + 5, col * 13 + 7 + 6, CIRCLE, 1);
        attroff(COLOR_PAIR(12 + !((row + col + i) & 1)));
    }
    for (int i = 1; i < 8; i++) { // going up
        attron(COLOR_PAIR(12 + !((row + col + i) & 1)));
        t_game  copy = *game;
        if (row - i < 0)
            break ;
        copy.board[row - i][col].type = ROOK;
        copy.board[row - i][col].color = (game->turn == C_WHITE) ? C_WHITE : C_BLACK;
        copy.board[row][col].type = NONE;
        if (is_check(&copy, (game->turn == C_WHITE) ? C_WHITE : C_BLACK, king) || game->selected.row - i < 0 || (game->board[game->selected.row - i][game->selected.col].type && game->board[game->selected.row - i][game->selected.col].color == game->turn))
            break ;
        if (game->board[game->selected.row - i][game->selected.col].type && game->board[game->selected.row - i][game->selected.col].color != game->turn) {
            for (int k = 0; k < 5; k++) {
                mvchgat((game->selected.row - i) * 5 + k + 3, (game->selected.col) * 13 + 7, 13, A_BOLD, 17 - (((game->selected.row - i) + (game->selected.col)) & 1), NULL);
            }
            break ;
        }
        mvaddnwstr((row - i) * 5 + 5, col * 13 + 7 + 6, CIRCLE, 1);
        attroff(COLOR_PAIR(12 + !((row + col + i) & 1)));
    }
    for (int i = 1; i < 8; i++) { // going right
        attron(COLOR_PAIR(12 + !((row + col + i) & 1)));
        t_game  copy = *game;
        if (col + i > 7)
            break ;
        copy.board[row][col + i].type = ROOK;
        copy.board[row][col + i].color = (game->turn == C_WHITE) ? C_WHITE : C_BLACK;
        copy.board[row][col].type = NONE;
        if (is_check(&copy, (game->turn == C_WHITE) ? C_WHITE : C_BLACK, king) || game->selected.col + i > 7 || (game->board[game->selected.row][game->selected.col + i].type && game->board[game->selected.row][game->selected.col + i].color == game->turn))
            break ;
        if (game->board[game->selected.row][game->selected.col + i].type && game->board[game->selected.row][game->selected.col + i].color != game->turn) {
            for (int k = 0; k < 5; k++) {
                mvchgat((game->selected.row) * 5 + k + 3, (game->selected.col + i) * 13 + 7, 13, A_BOLD, 17 - (((game->selected.row) + (game->selected.col + i)) & 1), NULL);
            }
            break ;
        }
        mvaddnwstr(row * 5 + 5, (col + i) * 13 + 7 + 6, CIRCLE, 1);
        attroff(COLOR_PAIR(12 + !((row + col + i) & 1)));
    }
    for (int i = 1; i < 8; i++) { // going left
        attron(COLOR_PAIR(12 + !((row + col + i) & 1)));
        t_game  copy = *game;
        if (col - i < 0)
            break ;
        copy.board[row][col - i].type = ROOK;
        copy.board[row][col - i].color = (game->turn == C_WHITE) ? C_WHITE : C_BLACK;
        copy.board[row][col].type = NONE;
        if (is_check(&copy, (game->turn == C_WHITE) ? C_WHITE : C_BLACK, king) || game->selected.col - i < 0 || (game->board[game->selected.row][game->selected.col - i].type && game->board[game->selected.row][game->selected.col - i].color == game->turn))
            break ;
        if (game->board[game->selected.row][game->selected.col - i].type && game->board[game->selected.row][game->selected.col - i].color != game->turn) {
            for (int k = 0; k < 5; k++) {
                mvchgat((game->selected.row) * 5 + k + 3, (game->selected.col - i) * 13 + 7, 13, A_BOLD, 17 - (((game->selected.row) + (game->selected.col - i)) & 1), NULL);
            }
            break ;
        }
        mvaddnwstr(row * 5 + 5, (col - i) * 13 + 7 + 6, CIRCLE, 1);
        attroff(COLOR_PAIR(12 + !((row + col + i) & 1)));
    }
}
