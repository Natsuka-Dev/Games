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
    wint_t key = 0;
    t_board **chessboard = board_creation();
    if (!chessboard)
        return (1);
    // 1. Configurer l'environnement UTF-8 et initialiser ncurses
    setlocale(LC_ALL, "");
    initscr();
    cbreak();
    noecho();
    set_colors();
    keypad(stdscr, TRUE);

    // 5. Configurer les options du terminal
    // TODO: cbreak(), noecho(), keypad(...)

    // 6. Afficher du contenu Unicode
    // TODO: mvaddwstr(...)
    while (key != 'q') {
        key = getch();
        erase();
        addch(key);
        addstr("\n");
        addstr("\n");
        board_display(chessboard);
        refresh(); // Actualiser l'affichage
    }
    endwin(); // Terminer proprement ncurses
    return (0);
}
