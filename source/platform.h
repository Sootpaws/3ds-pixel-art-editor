#ifndef _H_PLATFORM
#define _H_PLATFORM

// Compiling for 3DS, use libctru
#ifdef __3DS__

#include "3ds.h"

// Compiling for a "normal" machine
#endif
#ifndef __3DS__

#include <stdint.h>

typedef uint8_t u8;
typedef uint16_t u16;
typedef uint32_t u32;
typedef int8_t s8;
typedef int16_t s16;

enum {
    KEY_A = 1 << 0,
    KEY_B = 1 << 1,
    KEY_X = 1 << 2,
    KEY_Y = 1 << 3,
    KEY_L = 1 << 4,
    KEY_R = 1 << 5,
    KEY_START = 1 << 6,
};

typedef struct {
	s16 dx;
	s16 dy;
} circlePosition;

typedef struct {
	u16 px;
	u16 py;
} touchPosition;

#endif

// Platform abstraction functions

void platform_setup();
void platform_exit();
bool check_loop();

u8* get_framebuffer_top();
u8* get_framebuffer_bottom();
void end_frame();

u32 read_input(circlePosition* circle, touchPosition* touch);
char* prompt_text(char* hint);

// Percentage 0-100
u8 battery_level();

#endif
