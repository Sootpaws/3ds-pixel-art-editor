#include <3ds.h>
#include <stdio.h>

typedef struct {
    u8 b;
    u8 g;
    u8 r;
} FB_Pixel;

u8 image[256][256];

s16 ox;
s16 oy;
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
        ox += dx;
        oy += dy;
    }

    printf("\x1b[2;0HImage offset: %hi , %hi    ", ox, oy);
    if (use_tool) {
        printf("\x1b[3;0HUse: E  ");
    } else {
        printf("\x1b[3;0HUse:   D");
    }
    printf("\x1b[4;0HZoom: %hu (%lu)          ", (u16)(zoom >> 4), zoom);

    return false;
}

void render() {
    // Get framebuffer for this frame
    u16 fw;
    u16 fh;
    FB_Pixel* fb = (FB_Pixel*)gfxGetFramebuffer(GFX_BOTTOM, GFX_LEFT, &fh, &fw);

    for (u16 x = 0; x < fw; x++) {
        for (u16 y = 0; y < fh; y++) {
            FB_Pixel* pixel = &fb[(fh - 1 - y) + x * fh];
            s16 ix = x - ox;
            s16 iy = y - oy;
            u8 c;
            if (ix >= 0 && iy >= 0 && ix < 256 && iy < 256) {
                c = image[ix][iy];
            } else {
                c = 0;
            }
            pixel->r = c;
            pixel->g = c;
            pixel->b = c;
        }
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
    ox = 0;
    oy = 0;
    zoom = 256 << 4;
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
