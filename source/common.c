#include "common.h"
#include <math.h>

StateSave state_save;
StateCache state_cache;
StateSettings state_settings;

float get_zoom_factor() {
    return exp2(state_cache.draw_view.zoom / state_settings.zoom_sensitivity);
}

FramebufferPixel* Framebuffer_get_pixel(Framebuffer self, u16 x, u16 y) {
    return &self.buffer[(self.height - 1 - y) + x * self.height];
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
        return QUADRANT_BOUNARY;
    }
}

float pythagoras(float x, float y) {
    return sqrt(x * x + y * y);
}
