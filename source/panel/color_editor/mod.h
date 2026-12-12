#ifndef _H_PANEL_COLOR_EDITOR
#define _H_PANEL_COLOR_EDITOR

#include "../../common.h"

typedef enum {
    EDITOR_HEX,
    EDITOR_HSV,
} ColorEditor;

typedef struct {
    ColorEditor editor;
} StateColorEditor;

void initialize_panel_color_editor();

Color input_color_editor(Color current_color, touchPosition current_touch);
void render_color_editor(Framebuffer fb);

#endif
