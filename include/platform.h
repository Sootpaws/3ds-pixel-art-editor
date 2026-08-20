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
typedef int16_t s16;

typedef struct {
	s16 dx;
	s16 dy;
} circlePosition;

typedef struct {
	u16 px;
	u16 py;
} touchPosition;

#endif
#endif
