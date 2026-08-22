#include "colors.h"
#include "state.h"

void render_colors(Framebuffer fb) {
    for (u16 i = 0; i < state_save.colors.size; i++) {
        ColorEntry* entry = &state_save.colors.table[i];
        u8 c = 0x80;
        if (i > 0 && entry->display_index == 0) {
            // continue;
        } else {
            c = 0xff;
        }
        u16 start_x = i % COLORS_PER_ROW * COLOR_SIZE;
        u16 start_y = i / COLORS_PER_ROW * COLOR_SIZE;
        for (u8 x = COLOR_BORDER; x < COLOR_SIZE - COLOR_BORDER; x++) {
            for (u8 y = COLOR_BORDER; y < COLOR_SIZE - COLOR_BORDER; y++) {
                FramebufferPixel* pixel = Framebuffer_get_pixel(
                    fb, x + start_x, y + start_y
                );
                pixel->r = c;
                pixel->g = c;
                pixel->b = c;
            }
        }
    }
}
