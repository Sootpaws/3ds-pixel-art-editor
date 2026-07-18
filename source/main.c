#include <3ds.h>
#include <stdio.h>
#include <math.h>

typedef struct {
    u8 b;
    u8 g;
    u8 r;
} FB_Pixel;

u8 image[256][256];

float ox;
float oy;
u32 zoom;
touchPosition last_touch;

bool input() {
    hidScanInput();
    u32 keys = hidKeysHeld();

    bool use_tool = keys & (KEY_L | KEY_R);
    if (keys & KEY_START) return true;

    // Drag delta
    touchPosition current_touch;
    hidTouchRead(&current_touch);
    s16 dx = 0;
    s16 dy = 0;
    if (
        last_touch.px != 0 && last_touch.py != 0 &&
        current_touch.px != 0 && current_touch.py != 0
    ) {
        dx = current_touch.px - last_touch.px;
        dy = current_touch.py - last_touch.py;
    }
    last_touch = current_touch;

    if (use_tool) {
        zoom -= dy;
    } else {
        ox += dx / exp2(zoom / 64.0) * 256;
        oy += dy / exp2(zoom / 64.0) * 256;
    }

    printf("\x1b[2;0HImage offset: %f , %f    ", ox, oy);
    printf("\x1b[3;0HZoom: %f (%lu)        ", exp2(zoom / 64.0), zoom);

    return false;
}

void draw_pixel(FB_Pixel* fb, u16 fw, u16 fh, u16 fx, u16 fy, u16 ix, u16 iy, u16 sx, u16 sy) {
    u8 c = image[ix][iy];
    for (u16 yo = 0; yo < sy; yo++) {
        u16 y = fy + yo;
        if (y >= fh) continue;
        for (u16 xo = 0; xo < sx; xo++) {
            u16 x = fx + xo;
            if (x >= fw) continue;
            FB_Pixel* pixel = &fb[(fh - 1 - y) + x * fh];
            pixel->r = c;
            pixel->g = c;
            pixel->b = c;
        }
    }
}

void render() {
    // Get framebuffer for this frame
    u16 fw;
    u16 fh;
    FB_Pixel* fb = (FB_Pixel*)gfxGetFramebuffer(GFX_BOTTOM, GFX_LEFT, &fh, &fw);

    for (u16 x = 0; x < fw; x++) {
        for (u16 y = 0; y < fh; y++) {
            FB_Pixel* pixel = &fb[(fh - 1 - y) + x * fh];
            pixel->r = 0;
            pixel->g = 0;
            pixel->b = 0;
        }
    }

    // Based on the algorithm from
    // https://github.com/jagregory/abrash-black-book/blob/master/src/chapter-36.md
    u16 zs = exp2(zoom / 64.0);
    u16 step_min = zs / 256;
    u16 adj_up = (zs % 256) * 2;
    u16 adj_down = 256 * 2;
    s16 error = (zs % 256) - adj_down;
    if ((step_min & 1) != 0) {
        error += 256;
    }
    s16 error_x = error;
    s16 error_y = error;
    s16 fx = ox * exp2(zoom / 64.0) / 256 + fw / 2;
    for (u16 px = 0; px < 256; px++) {
        s16 fy = oy * exp2(zoom / 64.0) / 256 + fh / 2;
        u16 length_x = step_min;
        if ((error_x += adj_up) > 0) {
            length_x++;
            error_x -= adj_down;
        }
        if (fx + length_x >= 0 && fx < fw) {
            for (u16 py = 0; py < 256; py++) {
                u16 length_y = step_min;
                if ((error_y += adj_up) > 0) {
                    length_y++;
                    error_y -= adj_down;
                }
                if (fy + length_y >= 0 && fy < fh)
                    draw_pixel(fb, fw, fh, fx, fy, px, py, length_x, length_y);
                fy += length_y;
            }
        }
        fx += length_x;
        error_y = error;
    }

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
            image[x][y] = x ^ y;
        }
    }
    ox = -128;
    oy = -128;
    zoom = 500;
    last_touch.px = 0;
    last_touch.py = 0;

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
