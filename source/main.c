#include <3ds.h>
#include <stdlib.h>
#include <stdio.h>
#include <math.h>
#include "composite.h"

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

bool input() {
    hidScanInput();
    u32 keys = hidKeysHeld();

    bool use_tool = keys & (KEY_L | KEY_R);
    if (keys & KEY_START) return true;

    // Drag delta
    touchPosition current_touch;
    hidTouchRead(&current_touch);
    touchPosition last_touch = state_cache.input.last_touch;
    s16 drag_x = 0;
    s16 drag_y = 0;
    if (
        last_touch.px != 0 &&
        last_touch.py != 0 &&
        current_touch.px != 0 &&
        current_touch.py != 0
    ) {
        drag_x = current_touch.px - last_touch.px;
        drag_y = current_touch.py - last_touch.py;
    }
    state_cache.input.last_touch = current_touch;

    // Circle pad / X/Y/A/B
    s16 button_delta = 150;
    circlePosition current_circle;
    hidCircleRead(&current_circle);
    circlePosition last_circle = state_cache.input.last_circle;
    if (keys & KEY_X) current_circle.dy += button_delta;
    if (keys & KEY_B) current_circle.dy -= button_delta;
    if (keys & KEY_Y) current_circle.dx -= button_delta;
    if (keys & KEY_A) current_circle.dx += button_delta;
    state_cache.input.last_circle = current_circle;
    float circle_magnitude = get_circle_magnitude(current_circle);
    if (fabs(circle_magnitude) < 0.1) {
        // Inside dead zone
        current_circle.dx = 0;
        current_circle.dy = 0;
    }
    printf(
        "\x1b[2;0HCircle: %f : %hi , %hi    ",
        circle_magnitude,
        current_circle.dx,
        current_circle.dy
    );

    if (use_tool) {
        state_cache.draw_view.zoom -= drag_y;
    } else {
        float base_move = state_cache.image_size / get_zoom_factor();
        state_cache.draw_view.x += drag_x * base_move;
        state_cache.draw_view.y += drag_y * base_move;
    }

    return false;
}

typedef enum {
    QUADRANT_UP = 0,
    QUADRANT_DOWN = 1,
    QUADRANT_LEFT = 2,
    QUADRANT_RIGHT = 3,
    QUADRANT_BOUNARY = 4,
} Quadrant;

/// Get the quadrant of a point
/// Up is -Y, left is -X
/// boundary_size is effectively doubled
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

void render_tool_menu(Framebuffer fb) {
    // Menu parameters
    u16 outer_radius = 100;
    u16 inner_radius = 40;
    u16 select_scale = 10;
    u16 half_border = 2;
    FramebufferPixel color_main = { .r = 0x80, .g = 0x80, .b = 0x80 };
    FramebufferPixel color_border = { .r = 0x40, .g = 0x40, .b = 0x40 };
    u16 center_x = fb.width / 2;
    u16 center_y = fb.height / 2;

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
                if (pixel_quadrant != QUADRANT_BOUNARY) {
                    *pixel = color_main;
                } else {
                    *pixel = color_border;
                }
            }
        }
    }

    // Draw icons
}

void render() {
    // Get framebuffer for this frame
    Framebuffer fb;
    fb.buffer = (FramebufferPixel*)gfxGetFramebuffer(
        GFX_BOTTOM, GFX_LEFT,
        &fb.height, &fb.width
    );

    // Clear screen
    for (u16 x = 0; x < fb.width; x++) {
        for (u16 y = 0; y < fb.width; y++) {
            FramebufferPixel* pixel = Framebuffer_get_pixel(fb, x, y);
            pixel->r = 0;
            pixel->g = 0;
            pixel->b = 0;
        }
    }

    // render_image(fb);
    render_tool_menu(fb);

    // Display
    gfxFlushBuffers();
    gfxSwapBuffers();
}

int main(int argc, char** argv) {
    // Set up services
	gfxInitDefault();
	consoleInit(GFX_TOP, NULL);
	printf("\x1b[1;0HMrow!");

    state_cache.image_size = 256;

    state_save.image = malloc(
        state_cache.image_size *
        state_cache.image_size *
        sizeof(u8)
    );
	for (u16 x = 0; x < state_cache.image_size; x++) {
        for (u16 y = 0; y < state_cache.image_size; y++) {
            state_save.image[x + y * state_cache.image_size] =
                x ^ y;
        }
    }

    state_cache.draw_view.x = -state_cache.image_size / 2;
    state_cache.draw_view.y = -state_cache.image_size / 2;
    state_cache.draw_view.zoom = 500;
    state_cache.input.last_touch.px = 0;
    state_cache.input.last_touch.py = 0;
    state_cache.input.last_circle.dx = 0;
    state_cache.input.last_circle.dy = 0;

    state_settings.zoom_sensitivity = 64.0;
    state_settings.circle_dead_zone = 25;

	// Main loop
	while (aptMainLoop()) {
        if (input()) break;
        render();
		gspWaitForVBlank();
	}

	// Exit services
	gfxExit();
	return 0;
}
