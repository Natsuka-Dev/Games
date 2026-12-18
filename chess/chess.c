#include <unistd.h>
#include <stdlib.h>
#include <locale.h>
#include <ncursesw/curses.h>
#include <wchar.h>
#include <stdbool.h>

#include "all.h"

int main(int argc, char **argv) {
    (void)argc;
    (void)argv;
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
    board_display(&game, key);
    while (key != 'Q') {
        key = getch();
        erase();
        board_display(&game, key);
        refresh(); // Actualiser l'affichage
    }
    endwin(); // Terminer proprement ncurses
    return (0);
}

