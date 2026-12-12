#ifndef _H_PANEL_COLORS
#define _H_PANEL_COLORS

#include "../common.h"

#define COLORS_PER_ROW 10
#define COLOR_SIZE 32
#define COLOR_BORDER 2

typedef struct {
    u16 scroll;
} StateColors;

void initialize_panel_colors();

void render_colors(Framebuffer fb);

#endif
