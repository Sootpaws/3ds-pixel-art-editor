#include "common.h"
#include <math.h>
#include "state.h"

FramebufferPixel* Framebuffer_get_pixel(Framebuffer self, u16 x, u16 y) {
    return &self.buffer[(SCREEN_HEIGHT - 1 - y) + x * SCREEN_HEIGHT];
}

s16 screen_to_image_x(u16 screen_x) {
    return (screen_x - SCREEN_BOTTOM_WIDTH / 2) *
        state_cache.image_size / get_zoom_factor() -
        state_cache.draw_view.x;
}

s16 screen_to_image_y(u16 screen_y) {
    return (screen_y - SCREEN_HEIGHT / 2) *
        state_cache.image_size / get_zoom_factor() -
        state_cache.draw_view.y;
}

float get_circle_magnitude(circlePosition circle) {
    float magnitude = pythagoras(
        circle.dx, circle.dy
    );
    if (magnitude < state_settings.circle_dead_zone) {
        return 0;
    } else {
        return magnitude;
    }
}

bool in_bounds(s16 x, s16 y, u16 width, u16 height) {
    return x >= 0 && y >= 0 && x < width && y < height;
}

Quadrant get_quadrant(s16 x, s16 y, s16 boundary_size) {
    bool up_right = x - y > boundary_size;
    bool down_left = x - y < -boundary_size;
    bool up_left = x + y < -boundary_size;
    bool down_right = x + y > boundary_size;
    if (up_left && up_right) {
        return QUADRANT_UP;
    } else if (down_right && up_right) {
        return QUADRANT_RIGHT;
    } else if (down_right && down_left) {
        return QUADRANT_DOWN;
    } else if (up_left && down_left) {
        return QUADRANT_LEFT;
    } else {
        return QUADRANT_BOUNDARY;
    }
}

float pythagoras(float x, float y) {
    return sqrt(x * x + y * y);
}
