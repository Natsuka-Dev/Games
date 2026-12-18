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
    unsigned int pos[2] = {0, 0};
    wint_t key = 0;

    pos[0] = 0;
    pos[1] = 0;    
    t_board **chessboard = board_creation();
    if (!chessboard)
        return (1);
    // 1. Configurer l'environnement UTF-8 et initialiser ncurses
    setlocale(LC_ALL, "");
    initscr();
    curs_set(0);
    cbreak();
    noecho();
    set_colors();
    keypad(stdscr, TRUE);

    // 5. Configurer les options du terminal
    // TODO: cbreak(), keypad(...)

    while (key != 'q') {
        key = getch();
        erase();
        board_display(chessboard);
        move_board(key, pos);
        refresh(); // Actualiser l'affichage
    }
    endwin(); // Terminer proprement ncurses
    return (0);
}

