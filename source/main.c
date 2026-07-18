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

    printf(
        "\x1b[2;0HImage offset: %f , %f    ",
        state_cache.draw_view.x,
        state_cache.draw_view.y
    );
    printf(
        "\x1b[3;0HZoom: %f (%lu)        ",
        get_zoom_factor(),
        state_cache.draw_view.zoom
    );

    return false;
}

void render() {
    // Get framebuffer for this frame
    u16 fw;
    u16 fh;
    FB_Pixel* fb = (FB_Pixel*)gfxGetFramebuffer(GFX_BOTTOM, GFX_LEFT, &fh, &fw);

    // Clear screen
    for (u16 x = 0; x < fw; x++) {
        for (u16 y = 0; y < fh; y++) {
            FB_Pixel* pixel = &fb[(fh - 1 - y) + x * fh];
            pixel->r = 0;
            pixel->g = 0;
            pixel->b = 0;
        }
    }

    render_image(fb, fw, fh);

    gfxFlushBuffers();
    gfxSwapBuffers();
}

int main(int argc, char** argv) {
    // Set up services
	gfxInitDefault();
	consoleInit(GFX_TOP, NULL);
	printf("\x1b[1;0HMrow!");


    state_cache.image_size = 512;

    state_save.image = malloc(
        state_cache.image_size *
        state_cache.image_size *
        sizeof(u8)
    );
	for (u16 x = 0; x < state_cache.image_size; x++) {
        for (u16 y = 0; y < state_cache.image_size; y++) {
            state_save.image[x + y * state_cache.image_size] =
                ((x ^ y) & 0x01) * 255;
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
