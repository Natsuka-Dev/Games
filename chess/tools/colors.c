#include <ncursesw/curses.h>

#define GREEN 10
#define LIGHT_BEIGE 11
#define WHITE 12
#define BLACK 13
#define RED 14
#define GREEN_SELECTED 15
#define LIGHT_BEIGE_SELECTED 16
#define GREEN_CIRCLE 17
#define LIGHT_BEIGE_CIRCLE 18
#define GREEN_CIRCLE_DARK 19
#define LIGHT_BEIGE_CIRCLE_DARK 20
#define GREEN_DANGER 21
#define LIGHT_BEIGE_DANGER 22
#define LIGHT_BROWN 23
#define WARM_STONE 24
#define CHOCALATE 25

void    set_colors(void) {
    start_color();
    init_color(GREEN, 455, 584, 325);
    init_color(LIGHT_BEIGE, 925, 925, 820);
    init_color(BLACK, 0, 0, 0);
    init_color(WHITE, 1000, 1000, 1000);
    init_color(RED, 1000, 0, 0);
    init_color(GREEN_SELECTED, 741, 788, 369);
    init_color(LIGHT_BEIGE_SELECTED, 961, 961, 604);
    init_color(GREEN_CIRCLE, 792, 796, 706);
    init_color(LIGHT_BEIGE_CIRCLE, 388, 502, 286);
    init_color(GREEN_CIRCLE_DARK, 702, 706, 612);
    init_color(LIGHT_BEIGE_CIRCLE_DARK, 329, 427, 243);
    init_color(GREEN_DANGER, 560, 560, 330);
    init_color(LIGHT_BEIGE_DANGER, 820, 760, 560);
    init_color(LIGHT_BROWN, 165, 161, 145);
    init_color(WARM_STONE, 510, 502, 478);
    init_color(CHOCALATE, 157, 141, 137);

    init_pair(1, BLACK, GREEN);
    init_pair(2, BLACK, LIGHT_BEIGE);
    init_pair(3, RED, GREEN);
    init_pair(4, RED, LIGHT_BEIGE);
    init_pair(5, RED, GREEN_SELECTED);
    init_pair(6, RED, LIGHT_BEIGE_SELECTED);
    init_pair(7, WHITE, BLACK);
    init_pair(8, LIGHT_BROWN, WHITE);
    init_pair(9, WHITE, LIGHT_BROWN);
    init_pair(10, BLACK, GREEN_SELECTED);
    init_pair(11, BLACK, LIGHT_BEIGE_SELECTED);
    init_pair(12, LIGHT_BEIGE_CIRCLE_DARK, GREEN);
    init_pair(13, GREEN_CIRCLE_DARK, LIGHT_BEIGE);
    init_pair(14, BLACK, WHITE);
    init_pair(15, RED, 0);
    init_pair(16, BLACK, GREEN_DANGER);
    init_pair(17, BLACK, LIGHT_BEIGE_DANGER);
    init_pair(18, RED, GREEN_DANGER);
    init_pair(19, RED, LIGHT_BEIGE_DANGER);
    init_pair(20, WARM_STONE, CHOCALATE);
    init_pair(21, RED, LIGHT_BROWN);
}
