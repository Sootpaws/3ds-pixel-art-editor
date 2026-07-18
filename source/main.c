#include <3ds.h>
#include <stdlib.h>
#include <stdio.h>
#include "composite.h"

bool input() {
    hidScanInput();
    u32 keys = hidKeysHeld();

    bool use_tool = keys & (KEY_L | KEY_R);
    if (keys & KEY_START) return true;

    // Drag delta
    touchPosition current_touch;
    hidTouchRead(&current_touch);
    s16 drag_x = 0;
    s16 drag_y = 0;
    if (
        state_cache.last_touch.px != 0 &&
        state_cache.last_touch.py != 0 &&
        current_touch.px != 0 &&
        current_touch.py != 0
    ) {
        drag_x = current_touch.px - state_cache.last_touch.px;
        drag_y = current_touch.py - state_cache.last_touch.py;
    }
    state_cache.last_touch = current_touch;

    if (use_tool) {
        state_cache.draw_view.zoom -= drag_y;
    } else {
        float base_move = state_cache.image_size / get_zoom_factor();
        state_cache.draw_view.x += drag_x * base_move;
        state_cache.draw_view.y += drag_y * base_move;
    }

    return false;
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

    render_image(fb);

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
    state_cache.last_touch.px = 0;
    state_cache.last_touch.py = 0;

    state_settings.zoom_sensitivity = 64.0;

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
