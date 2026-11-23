#ifndef _H_PANEL_COLOR_EDITOR_HSV
#define _H_PANEL_COLOR_EDITOR_HSV

#include "../../common.h"

Color input_color_editor_hsv(Color current_color, touchPosition current_touch);
void render_color_editor_hsv(Framebuffer fb, Color current_color);

#endif
