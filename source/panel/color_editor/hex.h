#ifndef _H_PANEL_COLOR_EDITOR_HEX
#define _H_PANEL_COLOR_EDITOR_HEX

#include "../../common.h"

Color input_color_editor_hex(Color current_color, touchPosition current_touch);
void render_color_editor_hex(Framebuffer fb, Color current_color);

#endif
