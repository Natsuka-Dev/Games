#include <ncursesw/curses.h>

#include "../all.h"

#define GREEN 10
#define LIGHT_BEIGE 11
#define WHITE 12
#define BLACK 13
#define RED 14

void    set_colors(void) {
    start_color();
    init_color(GREEN, 455, 584, 325);
    init_color(LIGHT_BEIGE, 925, 925, 820);
    init_color(BLACK, 0, 0, 0);
    init_color(WHITE, 256, 256, 256);
    init_color(RED, 1000, 0, 0);

    init_pair(1, WHITE, GREEN);
    init_pair(2, WHITE, LIGHT_BEIGE);
    init_pair(3, BLACK, GREEN);
    init_pair(4, BLACK, LIGHT_BEIGE);
    init_pair(5, RED, GREEN);
    init_pair(6, RED, LIGHT_BEIGE);
    init_pair(7, WHITE, BLACK);
}

/*
attron(COLOR_PAIR(i * 2 + font));
printw("%s", str);
attroff(COLOR_PAIR(i * 2 + font));
*/