#ifndef _H_COMMON
#define _H_COMMON

#include "platform.h"

#define SCREEN_TOP_WIDTH 400
#define SCREEN_BOTTOM_WIDTH 320
#define SCREEN_HEIGHT 240

typedef struct {
    u8 r;
    u8 g;
    u8 b;
} Color;

/// A pixel of a BGR8 framebuffer
typedef struct {
    u8 b;
    u8 g;
    u8 r;
} FramebufferPixel;

/// Framebuffer data
typedef struct {
    u16 width;
    u16 pitch;
    u16 offset;
    FramebufferPixel* buffer;
} Framebuffer;

FramebufferPixel* Framebuffer_get_pixel(Framebuffer self, u16 x, u16 y);

s16 screen_to_image_x(u16 screen_x);
s16 screen_to_image_y(u16 screen_y);

float get_circle_magnitude(circlePosition circle);

bool in_bounds(s16 x, s16 y, u16 width, u16 height);

typedef enum {
    QUADRANT_UP,
    QUADRANT_DOWN,
    QUADRANT_LEFT,
    QUADRANT_RIGHT,
    QUADRANT_BOUNDARY,
} Quadrant;

/// Get the quadrant of a point
/// Up is -Y, left is -X
/// boundary_size is effectively doubled
Quadrant get_quadrant(s16 x, s16 y, s16 boundary_size);

float pythagoras(float x, float y);

#endif
