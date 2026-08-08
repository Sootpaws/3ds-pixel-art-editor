#ifndef _H_UI
#define _H_UI

#include "common.h"

typedef enum {
    MENU_NONE,
    MENU_MAIN,
    MENU_MISC,
    MENU_DRAW,
    MENU_COLOR,
} Menu;

void input_menu(
    float circle_magnitude,
    circlePosition last_circle,
    float last_circle_magnitude
);

void render_menu(Framebuffer fb);

void select_menu_main(Quadrant input_quadrant);
void select_menu_misc(Quadrant input_quadrant);
void select_menu_draw(Quadrant input_quadrant);
void select_menu_color(Quadrant input_quadrant);

#endif
