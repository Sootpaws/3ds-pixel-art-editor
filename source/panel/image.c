#include "../composite.h"
#include "../state.h"

static Color color_at(u16 x, u16 y);

void initialize_panel_image() {
    state_cache.panel.image.x = -state_cache.image_size / 2;
    state_cache.panel.image.y = -state_cache.image_size / 2;
    state_cache.panel.image.zoom = 500;
}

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
    s16 fx = state_cache.panel.image.x * get_zoom_factor() / image_size +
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
            s16 fy = state_cache.panel.image.y * get_zoom_factor() / image_size +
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
                    Color color = color_at(ix, iy);
                    for (u16 px = 0; px < length_x; px++) {
                        u16 x = fx + px;
                        if (x >= fb.width) continue;
                        for (u16 py = 0; py < length_y; py++) {
                            u16 y = fy + py;
                            if (y >= SCREEN_HEIGHT) continue;
                            FramebufferPixel* pixel = Framebuffer_get_pixel(fb, x, y);
                            pixel->r = color.r;
                            pixel->g = color.g;
                            pixel->b = color.b;
                        }
                    }
                }
                fy += length_y;
            }
        }
        fx += length_x;
    }
}

static Color color_at(u16 x, u16 y) {
    Color color = image_color_at(x, y);
    switch (state_cache.current_tool) {
        case TOOL_LINE:
            if (
                state_cache.input.last_use_tool && (
                    state_cache.input.last_touch.px != 0 ||
                    state_cache.input.last_touch.py != 0
                ) && ((
                    x == screen_to_image_x(state_cache.input.drag_start.px) &&
                    y == screen_to_image_y(state_cache.input.drag_start.py)
                ) || (
                    x == screen_to_image_x(state_cache.input.last_touch.px) &&
                    y == screen_to_image_y(state_cache.input.last_touch.py)
                ))
            ) {
                color.r = 0xa0;
                color.g = 0xa0;
                color.b = 0xa0;
            }
        default:
            break;
    }
    return color;
}
