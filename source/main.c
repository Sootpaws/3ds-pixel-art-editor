#include <3ds.h>
#include <stdlib.h>
#include <stdio.h>
#include <math.h>
#include "state.h"
#include "composite.h"
#include "ui.h"
#include "tools.h"

bool input() {
    hidScanInput();
    bool in_menu = state_cache.current_menu != MENU_NONE;

    u32 keys = hidKeysHeld();
    if (keys & KEY_START) return true;
    bool last_use_tool = state_cache.input.last_use_tool;
    bool use_tool = (keys & (KEY_L | KEY_R)) && !in_menu;
    state_cache.input.last_use_tool = use_tool;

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

    input_menu(circle_magnitude, last_circle, last_circle_magnitude);
    input_tools(
        use_tool, last_use_tool,
        current_touch, last_touch,
        touch_active, last_touch_active,
        drag_x, drag_y
    );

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
    render_menu(lower_fb);

    switch (state_cache.current_tool) {
        case TOOL_ZOOM:
	        printf("\x1b[2;0HTool: Zoom  ");
	        break;
	    case TOOL_DRAW:
	        printf("\x1b[2;0HTool: Draw  ");
	        break;
	    case TOOL_LINE:
	        printf("\x1b[2;0HTool: Line  ");
	        break;
	    case TOOL_SAMPLE:
	        printf("\x1b[2;0HTool: Sample");
	        break;
	}
    printf(
        "\x1b[3;0HUndo: %hhu [ %hhu ] %hhu      ",
        state_cache.undo.start,
        state_cache.undo.current,
        state_cache.undo.end
    );
    printf("\x1b[4;0HColor: %hu    ", state_cache.current_color);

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

    state_cache.current_color = 255;
    state_cache.current_tool = TOOL_ZOOM;
    state_cache.current_menu = MENU_NONE;
    for (u8 i = 0; i < UNDO_BUFFER_SIZE; i++) {
        UndoEntry* entry = &state_cache.undo.buffer[i];
        entry->pixels_changed = NULL;
    }
    state_cache.undo.start = 0;
    state_cache.undo.end = 0;
    state_cache.undo.current = 0;
    state_cache.draw_view.x = -state_cache.image_size / 2;
    state_cache.draw_view.y = -state_cache.image_size / 2;
    state_cache.draw_view.zoom = 500;
    state_cache.input.last_use_tool = false;
    state_cache.input.last_touch.px = 0;
    state_cache.input.last_touch.py = 0;
    state_cache.input.drag_start.px = 0;
    state_cache.input.drag_start.py = 0;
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
