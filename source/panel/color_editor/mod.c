#include "mod.h"
#include "../../common.h"
#include "../../icon.h"
#include "../../state.h"
#include "hex.h"
#include "hsv.h"

#define self state_cache.panel.color_editor

void initialize_panel_color_editor() {
    self.editor = EDITOR_HSV;
}

Color input_color_editor(Color current_color, touchPosition current_touch) {
    switch (self.editor) {
        case EDITOR_HEX:
            return input_color_editor_hex(current_color, current_touch);
        default:
        case EDITOR_HSV:
            return input_color_editor_hsv(current_color, current_touch);
    }
}

void render_color_editor(Framebuffer fb) {
    Color current_color = state_save.colors.table[
        state_cache.current_color
    ].as.present.color;

    if (!state_cache.input.last_use_tool) {
        switch (self.editor) {
            case EDITOR_HEX:
                return render_color_editor_hex(fb, current_color);
            case EDITOR_HSV:
                return render_color_editor_hsv(fb, current_color);
        }
    } else {
        render_text(fb, SCREEN_BOTTOM_WIDTH / 4 * 1 - 24, SCREEN_HEIGHT / 2, "HSV");
        render_text(fb, SCREEN_BOTTOM_WIDTH / 4 * 3 - 24, SCREEN_HEIGHT / 2, "HEX");
    }
}
