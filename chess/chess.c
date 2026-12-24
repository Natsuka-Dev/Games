#include <locale.h>
#include <ncursesw/curses.h>
#include <wchar.h>

#include "all.h"

int main(void) {
    int lines = 46;
    int columns = 181;
    int rows = 0;
    int cols = 0;
    t_game game;
    wint_t key = 0;

    game_init(&game);
    setlocale(LC_ALL, "");
    initscr();
    curs_set(0);
    cbreak();
    noecho();
    set_colors();
    keypad(stdscr, TRUE);
    getmaxyx(stdscr, rows, cols);
    while (rows < lines || cols < columns) {
        erase();
        mvprintw(1, 3, "Screen too small (%d x %d, need %d x %d), press 'Q' to exit", cols, rows, columns, lines);
        key = getch();
        getmaxyx(stdscr, rows, cols);
        if (key == 'Q') {
            endwin();
            return (0);
        }
    }
    board_display(&game, key);
    while (key != 'Q' && game.status != QUIT) {
        key = getch();
        erase();
        board_display(&game, key);
        refresh();
    }
    endwin();
    return (0);
}
