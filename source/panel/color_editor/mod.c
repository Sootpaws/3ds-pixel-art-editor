#include "../../common.h"
#include "../../state.h"
#include "hex.h"

Color input_color_editor(Color current_color, touchPosition current_touch) {
    return input_color_editor_hex(current_color, current_touch);
}

void render_color_editor(Framebuffer fb) {
    Color current_color = state_save.colors.table[
        state_cache.current_color
    ].as.present.color;
    render_color_editor_hex(fb, current_color);
}
