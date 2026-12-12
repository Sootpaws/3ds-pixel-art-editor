#include "colors.h"
#include "../icon.h"
#include "../state.h"

#define BORDER_MAIN_END (COLOR_BORDER - 1)
#define BORDER_FRAME_START (COLOR_SIZE - COLOR_BORDER)
#define BORDER_MAIN_START (BORDER_FRAME_START + 1)

void initialize_panel_colors() {
    state_cache.panel.colors.scroll = 0;
}

void render_colors(Framebuffer fb) {
    u16 colors_per_row = fb.width / COLOR_SIZE;
    for (u16 i = 0; i < state_save.colors.size; i++) {
        ColorEntry* entry = &state_save.colors.table[i];
        if (i > 0 && entry->display_index == 0) {
            continue;
        }
        s16 start_x = entry->display_index % colors_per_row * COLOR_SIZE;
        s16 start_y = entry->display_index / colors_per_row * COLOR_SIZE -
            state_cache.panel.colors.scroll *
            ((SCREEN_BOTTOM_WIDTH / COLOR_SIZE) / (fb.width / COLOR_SIZE));
        if (start_y + COLOR_SIZE < 0 || start_y > SCREEN_HEIGHT) continue;
        bool active = state_cache.current_color == i;
        for (u8 y = 0; y < COLOR_SIZE; y++) {
            if (start_y + y < 0 || start_y + y >= SCREEN_HEIGHT) continue;
            for (u8 x = 0; x < COLOR_SIZE; x++) {
                FramebufferPixel* pixel = Framebuffer_get_pixel(
                    fb, x + start_x, y + start_y
                );
                Color color;
                if (
                    x < BORDER_MAIN_END || y < BORDER_MAIN_END ||
                    x >= BORDER_MAIN_START || y >= BORDER_MAIN_START
                ) {
                    if (active) {
                        color.r = 0xff;
                        color.g = 0xff;
                        color.b = 0xff;
                    } else {
                        color.r = 0xa0;
                        color.g = 0xa0;
                        color.b = 0xa0;
                    }
                } else if (
                    x < COLOR_BORDER || y < COLOR_BORDER ||
                    x >= BORDER_FRAME_START || y >= BORDER_FRAME_START
                ) {
                    color.r = 0x00;
                    color.g = 0x00;
                    color.b = 0x00;
                } else {
                    color = entry->as.present.color;
                }
                pixel->r = color.r;
                pixel->g = color.g;
                pixel->b = color.b;
            }
        }
    }
}
