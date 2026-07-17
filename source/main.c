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
touchPosition lastTouch;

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
    lastTouch.px = 0;
    lastTouch.py = 0;

	// Main loop
	while (aptMainLoop()) {
		// Scan all the inputs. This should be done once for each frame
		hidScanInput();

		// hidKeysDown returns information about which buttons have been just
		// pressed (and they weren't in the previous frame)
		u32 kDown = hidKeysDown();

		if (kDown & KEY_START) break; // break in order to return to hbmenu

        touchPosition currentTouch;
        hidTouchRead(&currentTouch);
        if (
            lastTouch.px != 0 && lastTouch.py != 0 &&
            currentTouch.px != 0 && currentTouch.py != 0
        ) {
            ox += currentTouch.px - lastTouch.px;
            oy += currentTouch.py - lastTouch.py;
        }
        lastTouch = currentTouch;
    	printf("\x1b[2;0HImage offset: %hi , %hi    ", ox, oy);

        render();
		gspWaitForVBlank();
	}

	// Exit services
	gfxExit();
	return 0;
}
