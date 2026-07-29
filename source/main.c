#include <3ds.h>
#include <stdlib.h>
#include <stdio.h>
#include <math.h>
#include "state.h"
#include "composite.h"
#include "ui.h"

// Main:
//     ???
//     Draw
//     Colors
//     Select
// ???:
//     Zoom
//     Redo
//     ???
//     Undo
// Draw:
//     Bucket
//     Pencil
//     Eraser
//     Line
// Colors:
//     Eyedropper
//     ???
//     ???
//     ???
// Select:
//     ???
//     ???
//     ???
//     ???

void draw_line(u16 start_x, u16 start_y, u16 end_x, u16 end_y) {
    u16 t;
    // Swap start and end so that line always goes up in Y
    if (start_y > end_y) {
        t = start_x;
        start_x = end_x;
        end_x = t;
        t = start_y;
        start_y = end_y;
        end_y = t;
    }
    // Handling for lines going down in X
    u16 line_x = start_x;
    s8 x_advance = 1;
    if (start_x > end_x) {
        x_advance = -1;
        t = start_x;
        start_x = end_x;
        end_x = t;
    }
    // Setup calculations
    u16 dx = end_x - start_x;
    u16 dy = end_y - start_y;
    bool y_major = false;
    s8 y_advance = 1;
    if (dy > dx) {
        // Swap X and Y if Y-major
        y_major = true;
        t = dx;
        dx = dy;
        dy = t;
        line_x = start_y;
        start_y = start_x;
        t = end_y;
        end_y = end_x;
        end_x = t;
        t = x_advance;
        x_advance = y_advance;
        y_advance = t;
        if (y_advance < 0) {
            t = start_y;
            start_y = end_y;
            end_y = t;
        }
    }
    u16 step = dx / dy;
    u16 remaining = dx % dy;
    u16 adj_up = remaining * 2;
    u16 adj_down = dy * 2;
    s16 error = remaining - adj_down;
    if ((step & 1) != 0) {
        error += dy;
    }
    // Drawing
    for (u16 line_y = start_y; line_y != end_y; line_y += y_advance) {
        u16 length = step;
        if ((error += adj_up) > 0) {
            length++;
            error -= adj_down;
        }
        for (u16 i = 0; i < length; i++) {
            u16 x = line_x;
            u16 y = line_y;
            if (y_major) {
                x = line_y;
                y = line_x;
            }
            state_save.image[x + y * state_cache.image_size] = 255;
            line_x += x_advance;
        }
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
    bool touch_active = current_touch.px != 0 && current_touch.py != 0;
    bool last_touch_active = last_touch.px != 0 && last_touch.py != 0;
    if (touch_active && last_touch_active) {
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
    float circle_magnitude = get_circle_magnitude(current_circle);
    if (fabs(circle_magnitude) < 0.1) {
        // Inside dead zone
        current_circle.dx = 0;
        current_circle.dy = 0;
    }
    float last_circle_magnitude = get_circle_magnitude(last_circle);
    state_cache.input.last_circle = current_circle;

    // Tool menu
    if (circle_magnitude > 0.1) {
        if (state_cache.current_menu == MENU_NONE)
            state_cache.current_menu = MENU_TOOLS;
    } else {
        // Check for end of menu input
        if (last_circle_magnitude > 0.1) {
            Quadrant input_quadrant = get_quadrant(
                last_circle.dx,
                -last_circle.dy,
                -1 // Slightly overlapping quadrants, no boundary gaps
            );
            switch (input_quadrant) {
                case QUADRANT_UP:
                    state_cache.current_tool = TOOL_ZOOM;
                    break;
                case QUADRANT_RIGHT:
                    state_cache.current_tool = TOOL_DRAW;
                    break;
                case QUADRANT_DOWN:
                    state_cache.current_tool = TOOL_U1;
                    break;
                case QUADRANT_LEFT:
                    state_cache.current_tool = TOOL_U2;
                    break;
                case QUADRANT_BOUNDARY:
                    // Should be impossible
                    break;
            }
            state_cache.current_menu = MENU_NONE;
        }
    }

    if (use_tool) {
        switch (state_cache.current_tool) {
            case TOOL_ZOOM:
                state_cache.draw_view.zoom -= drag_y;
                break;
            case TOOL_DRAW:
                s16 start_x = screen_to_image_x(last_touch.px - drag_x);
                s16 start_y = screen_to_image_y(last_touch.py - drag_y);
                s16 end_x = screen_to_image_x(current_touch.px);
                s16 end_y = screen_to_image_y(current_touch.py);
                bool start_active = in_bounds(start_x, start_y,
                    state_cache.image_size,
                    state_cache.image_size
                ) && last_touch_active;
                bool end_active = in_bounds(end_x, end_y,
                    state_cache.image_size,
                    state_cache.image_size
                ) && touch_active;
                if (end_active) {
                    if (start_active) {
                        draw_line(start_x, start_y, end_x, end_y);
                    } else {
                        // Start action
                        draw_line(start_x, start_y, start_x, start_y);
                    }
                } else if (start_active) {
                    // End action
                }
            default:
                break;
        }
    } else {
        float base_move = state_cache.image_size / get_zoom_factor();
        state_cache.draw_view.x += drag_x * base_move;
        state_cache.draw_view.y += drag_y * base_move;
    }

    return false;
}

void render() {
    // Get framebuffers for this frame
    Framebuffer upper_fb;
    upper_fb.buffer = (FramebufferPixel*)gfxGetFramebuffer(
        GFX_TOP, GFX_LEFT,
        NULL, &upper_fb.width
    );
    Framebuffer lower_fb;
    lower_fb.buffer = (FramebufferPixel*)gfxGetFramebuffer(
        GFX_BOTTOM, GFX_LEFT,
        NULL, &lower_fb.width
    );

    // Clear screen
    for (u16 x = 0; x < lower_fb.width; x++) {
        for (u16 y = 0; y < SCREEN_HEIGHT; y++) {
            FramebufferPixel* pixel = Framebuffer_get_pixel(lower_fb, x, y);
            pixel->r = 0;
            pixel->g = 0;
            pixel->b = 0;
        }
    }

    render_image(lower_fb);
    render_tool_menu(lower_fb);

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

    state_cache.current_tool = TOOL_ZOOM;
    state_cache.current_menu = MENU_NONE;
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
