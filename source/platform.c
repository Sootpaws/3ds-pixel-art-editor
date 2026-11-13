#include "platform.h"
#include "common.h"

// Compiling for 3DS, use libctru
#ifdef __3DS__

void platform_setup() {
	gfxInitDefault();
	mcuHwcInit();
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

FramebufferPixel* Framebuffer_get_pixel(Framebuffer self, u16 x, u16 y) {
    return &self.buffer[(SCREEN_HEIGHT - 1 - y) + (x + self.offset) * SCREEN_HEIGHT];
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

char* prompt_text(char* hint) {
    static char buf[64];
    SwkbdState swkbd;

    swkbdInit(&swkbd, SWKBD_TYPE_NORMAL, 1, 64);
    swkbdInputText(&swkbd, &buf[0], 64);

    return &buf[0];
}

u8 battery_level() {
    u8 level;
    MCUHWC_GetBatteryLevel(&level);
    return level;
}

// Compiling for a "normal" machine
#else

#include <stddef.h>
#include <stdio.h>
#include <SDL3/SDL.h>

#define WINDOW_SCALING 2
#define BORDER_SIZE 10
#define BOTTOM_SCREEN_OFFSET_X ((SCREEN_TOP_WIDTH - SCREEN_BOTTOM_WIDTH) / 2 + BORDER_SIZE)
#define BOTTOM_SCREEN_OFFSET_Y (SCREEN_HEIGHT + BORDER_SIZE * 2)

struct {
    SDL_Window* window;
    SDL_Surface* framebuffer_top;
    SDL_Surface* framebuffer_bottom;
    bool running;
} state_platform;

void platform_setup() {
    SDL_Init(SDL_INIT_VIDEO);
    state_platform.window = SDL_CreateWindow(
        "pixel-art-editor",
        (SCREEN_TOP_WIDTH + BORDER_SIZE * 2) * WINDOW_SCALING,
        (SCREEN_HEIGHT * 2 + BORDER_SIZE * 3) * WINDOW_SCALING,
        0
    );
    state_platform.framebuffer_top = SDL_CreateSurface(
        SCREEN_TOP_WIDTH,SCREEN_HEIGHT,
        SDL_PIXELFORMAT_BGR24
    );
    state_platform.framebuffer_bottom = SDL_CreateSurface(
        SCREEN_BOTTOM_WIDTH, SCREEN_HEIGHT,
        SDL_PIXELFORMAT_BGR24
    );
    state_platform.running = true;
}

void platform_exit() {
    SDL_DestroyWindow(state_platform.window);
    SDL_DestroySurface(state_platform.framebuffer_top);
    SDL_DestroySurface(state_platform.framebuffer_bottom);
    SDL_Quit();
}

bool check_loop() {
    return state_platform.running;
}

u8* get_framebuffer_top() {
    return state_platform.framebuffer_top->pixels;
}

u8* get_framebuffer_bottom() {
    return state_platform.framebuffer_bottom->pixels;
}

FramebufferPixel* Framebuffer_get_pixel(Framebuffer self, u16 x, u16 y) {
    return &self.buffer[self.offset + x + y * self.pitch];
}

void end_frame() {
    SDL_Rect rect_top = {
        .x = BORDER_SIZE * WINDOW_SCALING,
        .y = BORDER_SIZE * WINDOW_SCALING,
        .w = SCREEN_TOP_WIDTH * WINDOW_SCALING,
        .h = SCREEN_HEIGHT * WINDOW_SCALING,
    };
    SDL_Rect rect_bottom = {
        .x = BOTTOM_SCREEN_OFFSET_X * WINDOW_SCALING,
        .y = BOTTOM_SCREEN_OFFSET_Y * WINDOW_SCALING,
        .w = SCREEN_BOTTOM_WIDTH * WINDOW_SCALING,
        .h = SCREEN_HEIGHT * WINDOW_SCALING,
    };

    SDL_Surface* window_surface = SDL_GetWindowSurface(state_platform.window);
    SDL_ClearSurface(window_surface, 0.1, 0.1, 0.1, 0.0);
    SDL_BlitSurfaceScaled(
        state_platform.framebuffer_top, NULL,
        window_surface, &rect_top, SDL_SCALEMODE_NEAREST
    );
    SDL_BlitSurfaceScaled(
        state_platform.framebuffer_bottom, NULL,
        window_surface, &rect_bottom, SDL_SCALEMODE_NEAREST
    );

    SDL_UpdateWindowSurface(state_platform.window);
}

u32 read_input(circlePosition* circle, touchPosition* touch) {
    // Handle SDL stuff
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
        switch (event.type) {
            case SDL_EVENT_QUIT:
                state_platform.running = false;
            default:
                break;
        }
    }
    const bool* keys = SDL_GetKeyboardState(NULL);

    // Just use the emulated X/Y/A/B buttons for menuing
    circle->dx = 0;
    circle->dy = 0;

    // Touch input from mouse, gated by Q
    float mx;
    float my;
    SDL_GetMouseState(&mx, &my);
    touch->px = mx / WINDOW_SCALING - BOTTOM_SCREEN_OFFSET_X;
    touch->py = my / WINDOW_SCALING - BOTTOM_SCREEN_OFFSET_Y;
    if (!keys[SDL_SCANCODE_Q] && !keys[SDL_SCANCODE_E]) {
        touch->px = 0;
        touch->py = 0;
    }

    // Buttons from keyboard
    u32 buttons = 0;
    if (keys[SDL_SCANCODE_D]) buttons |= KEY_A;
    if (keys[SDL_SCANCODE_S]) buttons |= KEY_B;
    if (keys[SDL_SCANCODE_W]) buttons |= KEY_X;
    if (keys[SDL_SCANCODE_A]) buttons |= KEY_Y;
    if (
        keys[SDL_SCANCODE_E] ||
        keys[SDL_SCANCODE_LSHIFT] ||
        keys[SDL_SCANCODE_RSHIFT]
    ) buttons |= KEY_R;
    if (keys[SDL_SCANCODE_ESCAPE]) buttons |= KEY_START;

    return buttons;
}

char* prompt_text(char* hint) {
    printf("%s\n> ", hint);

    static char buf[64];
    if (fgets(&buf[0], 64, stdin) == NULL) {
        // TDOO: Error handling?
    }

    size_t length = strlen(buf);
    if (length > 0 && buf[length - 1] == '\n') buf[length - 1] = 0;

    return &buf[0];
}

u8 battery_level() {
    int level;
    SDL_GetPowerInfo(NULL, &level);
    return level;
}

#endif
