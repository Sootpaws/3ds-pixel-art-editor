#ifndef _H_PANEL_COLOR_PICKER
#define _H_PANEL_COLOR_PICKER

#include "../../common.h"

Color input_editor_hex(
    Color current_color,
    touchPosition current_touch
);
void render_editor_hex(Framebuffer fb);

#endif
