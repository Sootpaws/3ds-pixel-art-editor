#include "platform.h"

// Compiling for 3DS, use libctru
#ifdef __3DS__

void platform_setup() {
	gfxInitDefault();
	consoleInit(GFX_TOP, NULL);
}

void platform_exit() {
	gfxExit();
}

bool check_loop() {
    return aptMainLoop();
}

u8* get_framebuffer_top() {
    return gfxGetFramebuffer(GFX_TOP, GFX_LEFT, NULL, NULL);
}

u8* get_framebuffer_bottom() {
    return gfxGetFramebuffer(GFX_BOTTOM, GFX_LEFT, NULL, NULL);
}

void end_frame() {
    gfxFlushBuffers();
    gfxSwapBuffers();
    gspWaitForVBlank();
}

u32 read_input(circlePosition* circle, touchPosition* touch) {
    hidScanInput();
    hidTouchRead(touch);
    hidCircleRead(circle);
    return hidKeysHeld();
}

// Compiling for a "normal" machine
#endif
#ifndef __3DS__

#include <stddef.h>

void platform_setup() {
    // TODO
}

void platform_exit() {
    // TODO
}

bool check_loop() {
    // TODO
    return false;
}

u8* get_framebuffer_top() {
    // TODO
    return NULL;
}

u8* get_framebuffer_bottom() {
    // TODO
    return NULL;
}

void end_frame() {
    // TODO
}

u32 read_input(circlePosition* circle, touchPosition* touch) {
    // TODO
    return 0;
}

#endif
