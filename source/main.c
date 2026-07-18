#include <3ds.h>
#include <stdio.h>
#include <math.h>

typedef struct {
    u8 b;
    u8 g;
    u8 r;
} FB_Pixel;

/// State saved as part of the current image
struct {
    u8 image[256][256];
} state_save;

/// State lost when the editor is closed
struct {
    /// Drawing view parameters
    struct {
        float x;
        float y;
        /// Raw zoom accumulator, use get_zoom_factor for the
        /// actual scaling factor
        u32 zoom;
    } draw_view;

    touchPosition last_touch;
} state_cache;

/// State saved as part of the user settings
struct {
    float zoom_sensitivity;
} state_settings;

float get_zoom_factor() {
    return exp2(state_cache.draw_view.zoom / state_settings.zoom_sensitivity);
}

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
        float base_move = 256 / get_zoom_factor();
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

void render_image(FB_Pixel* fb, u16 fw, u16 fh) {
    // Based on the algorithm from
    // https://github.com/jagregory/abrash-black-book/blob/master/src/chapter-36.md
    u16 image_size = 256;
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
    s16 fx = state_cache.draw_view.x * get_zoom_factor() / image_size + fw / 2;
    for (u16 ix = 0; ix < image_size; ix++) {
        // X stepping
        u16 length_x = step;
        if ((error_x += adj_up) > 0) {
            length_x++;
            error_x -= adj_down;
        }
        // Y loop
        if (fx + length_x >= 0 && fx < fw) {
            s16 error_y = error;
            s16 fy = state_cache.draw_view.y * get_zoom_factor() / image_size + fh / 2;
            for (u16 iy = 0; iy < image_size; iy++) {
                // Y stepping
                u16 length_y = step;
                if ((error_y += adj_up) > 0) {
                    length_y++;
                    error_y -= adj_down;
                }
                // Draw pixel
                if (fy + length_y >= 0 && fy < fh) {
                    u8 c = state_save.image[ix][iy];
                    for (u16 py = 0; py < length_y; py++) {
                        u16 y = fy + py;
                        if (y >= fh) continue;
                        for (u16 px = 0; px < length_x; px++) {
                            u16 x = fx + px;
                            if (x >= fw) continue;
                            FB_Pixel* pixel = &fb[(fh - 1 - y) + x * fh];
                            pixel->r = c;
                            pixel->g = c;
                            pixel->b = c;
                        }
                    }
                }
                fy += length_y;
            }
        }
        fx += length_x;
    }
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
	gfxInitDefault();

	//Initialize console on top screen. Using NULL as the second argument tells
	// the console library to use the internal console structure as current one
	consoleInit(GFX_TOP, NULL);

	printf("\x1b[1;0HMrow!");

	for (u16 x = 0; x < 256; x++) {
        for (u16 y = 0; y < 256; y++) {
            state_save.image[x][y] = x ^ y;
        }
    }

    state_cache.draw_view.x = -128;
    state_cache.draw_view.y = -128;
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
