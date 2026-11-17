#ifndef _H_COLORS
#define _H_COLORS

#include "../../common.h"

#define COLORS_PER_ROW 10
#define COLOR_SIZE 32
#define COLOR_BORDER 2

void render_colors(Framebuffer fb);

Color input_editor_hex(
    Color current_color,
    touchPosition current_touch
);
void render_editor_hex(Framebuffer fb);

#endif
