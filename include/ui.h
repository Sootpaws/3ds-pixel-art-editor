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
    float last_circle_magnitude,
    bool use_key
);

void render_menu(Framebuffer fb);

#endif
