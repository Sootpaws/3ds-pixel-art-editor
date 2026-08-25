#include "colors.h"
#include "state.h"

#define BORDER_MAIN_END (COLOR_BORDER - 1)
#define BORDER_FRAME_START (COLOR_SIZE - COLOR_BORDER)
#define BORDER_MAIN_START (BORDER_FRAME_START + 1)

void render_colors(Framebuffer fb) {
    for (u16 i = 0; i < state_save.colors.size; i++) {
        ColorEntry* entry = &state_save.colors.table[i];
        if (i > 0 && entry->display_index == 0) {
            continue;
        }
        u16 start_x = entry->display_index % COLORS_PER_ROW * COLOR_SIZE;
        u16 start_y = entry->display_index / COLORS_PER_ROW * COLOR_SIZE;
        bool active = state_cache.current_color == i;
        for (u8 x = 0; x < COLOR_SIZE; x++) {
            for (u8 y = 0; y < COLOR_SIZE; y++) {
                FramebufferPixel* pixel = Framebuffer_get_pixel(
                    fb, x + start_x, y + start_y
                );
                u8 r;
                u8 g;
                u8 b;
                if (
                    x < BORDER_MAIN_END || y < BORDER_MAIN_END ||
                    x >= BORDER_MAIN_START || y >= BORDER_MAIN_START
                ) {
                    if (active) {
                        r = 0xff;
                        g = 0xff;
                        b = 0xff;
                    } else {
                        r = 0xa0;
                        g = 0xa0;
                        b = 0xa0;
                    }
                } else if (
                    x < COLOR_BORDER || y < COLOR_BORDER ||
                    x >= BORDER_FRAME_START || y >= BORDER_FRAME_START
                ) {
                    r = 0x00;
                    g = 0x00;
                    b = 0x00;
                } else {
                    r = entry->as.present.r;
                    g = entry->as.present.g;
                    b = entry->as.present.b;
                }
                pixel->r = r;
                pixel->g = g;
                pixel->b = b;
            }
        }
    }
}
