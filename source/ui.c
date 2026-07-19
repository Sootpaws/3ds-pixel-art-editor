#include <math.h>
#include "state.h"
#include "ui.h"

void render_tool_menu(Framebuffer fb) {
    if (state_cache.current_menu == MENU_NONE) return;

    // Menu parameters
    u16 outer_radius = 100;
    u16 inner_radius = 40;
    u16 select_scale = 10;
    u16 half_border = 2;
    FramebufferPixel color_main = { .r = 0x80, .g = 0x80, .b = 0x80 };
    FramebufferPixel color_border = { .r = 0x40, .g = 0x40, .b = 0x40 };
    u16 center_x = fb.width / 2;
    u16 center_y = SCREEN_HEIGHT / 2;

    // Animation values
    float circle_magnitude = get_circle_magnitude(state_cache.input.last_circle);
    float select_mod = fmin(
        circle_magnitude - state_settings.circle_dead_zone,
        100
    ) / 100;
    if (circle_magnitude < 0.1) select_mod = 0;
    Quadrant circle_quadrant = get_quadrant(
        state_cache.input.last_circle.dx,
        -state_cache.input.last_circle.dy,
        -1 // Slightly overlapping quadrants, no boundary gaps
    );

    // Draw menu base
    s16 left = -outer_radius - select_scale;
    s16 right = outer_radius + select_scale;
    s16 top = -outer_radius - select_scale;
    s16 bottom = outer_radius + select_scale;
    for (s16 x = left; x <= right; x++) {
        for (s16 y = top; y <= bottom; y++) {
            FramebufferPixel* pixel = Framebuffer_get_pixel(
                fb, x + center_x, y + center_y
            );
            Quadrant pixel_quadrant = get_quadrant(x, y, half_border);
            float distance = pythagoras(x, y);
            if (pixel_quadrant == circle_quadrant)
                distance -= select_mod * select_scale;
            if (distance <= outer_radius && distance > inner_radius) {
                if (pixel_quadrant != QUADRANT_BOUNDARY) {
                    *pixel = color_main;
                } else {
                    *pixel = color_border;
                }
            }
        }
    }

    // Draw icons
}
