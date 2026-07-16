#include <3ds.h>
#include <stdio.h>

void render() {
    // Get framebuffer for this frame
    u16 fw;
    u16 fh;
    u8* fb = gfxGetFramebuffer(GFX_BOTTOM, GFX_LEFT, &fh, &fw);
	printf("\x1b[2;0HBottom screen is %hu x %hu", fw, fh);

    for (u16 x = 0; x < fw; x++) {
        for (u16 y = 0; y < fh; y++) {
            u8 c = x ^ y;
            fb[((fh - 1 - y) + x * fh) * 3 + 2] = c;
            fb[((fh - 1 - y) + x * fh) * 3 + 1] = c;
            fb[((fh - 1 - y) + x * fh) * 3 + 0] = c;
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

	// Main loop
	while (aptMainLoop()) {
		// Scan all the inputs. This should be done once for each frame
		hidScanInput();

		// hidKeysDown returns information about which buttons have been just
		// pressed (and they weren't in the previous frame)
		u32 kDown = hidKeysDown();

		if (kDown & KEY_START) break; // break in order to return to hbmenu

        render();
		gspWaitForVBlank();
	}

	// Exit services
	gfxExit();
	return 0;
}
