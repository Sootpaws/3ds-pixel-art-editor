#include "composite.h"
#include "state.h"

void render_image(Framebuffer fb) {
    // Based on the algorithm from
    // https://github.com/jagregory/abrash-black-book/blob/master/src/chapter-36.md
    u16 image_size = state_cache.image_size;
    u16 step = get_zoom_factor() / image_size;
    u16 remaining = (u16)get_zoom_factor() % image_size;
    u16 adj_up = remaining * 2;
    u16 adj_down = image_size * 2;
    s16 error = remaining - adj_down;
    if ((step & 1) != 0) {
        error += image_size;
    }
    // X loop
    s16 error_x = error;
    s16 fx = state_cache.draw_view.x * get_zoom_factor() / image_size +
        fb.width / 2;
    for (u16 ix = 0; ix < image_size; ix++) {
        // X stepping
        u16 length_x = step;
        if ((error_x += adj_up) > 0) {
            length_x++;
            error_x -= adj_down;
        }
        // Y loop
        if (fx + length_x >= 0 && fx < fb.width) {
            s16 error_y = error;
            s16 fy = state_cache.draw_view.y * get_zoom_factor() / image_size +
                SCREEN_HEIGHT / 2;
            for (u16 iy = 0; iy < image_size; iy++) {
                // Y stepping
                u16 length_y = step;
                if ((error_y += adj_up) > 0) {
                    length_y++;
                    error_y -= adj_down;
                }
                // Draw pixel
                if (fy + length_y >= 0 && fy < SCREEN_HEIGHT) {
                    ColorEntry* c = &state_save.colors.table[
                        state_save.image[ix + iy * image_size]
                    ];
                    for (u16 px = 0; px < length_x; px++) {
                        u16 x = fx + px;
                        if (x >= fb.width) continue;
                        for (u16 py = 0; py < length_y; py++) {
                            u16 y = fy + py;
                            if (y >= SCREEN_HEIGHT) continue;
                            FramebufferPixel* pixel = Framebuffer_get_pixel(fb, x, y);
                            pixel->r = c->as.present.color.r;
                            pixel->g = c->as.present.color.g;
                            pixel->b = c->as.present.color.b;
                        }
                    }
                }
                fy += length_y;
            }
        }
        fx += length_x;
    }
}
