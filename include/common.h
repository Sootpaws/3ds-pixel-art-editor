#ifndef _H_COMMON
#define _H_COMMON

#include <3ds.h>

/// State saved as part of the current image
typedef struct {
    u8* image;
} StateSave;
extern StateSave state_save;

/// State lost when the editor is closed
typedef struct {
    // This is computed from the image's layer data
    u16 image_size;

    /// Drawing view parameters
    struct {
        float x;
        float y;
        /// Raw zoom accumulator, use get_zoom_factor for the
        /// actual scaling factor
        u32 zoom;
    } draw_view;

    /// Input tracking data
    struct {
        touchPosition last_touch;
        // This includes additions from the X/Y/A/B buttons
        circlePosition last_circle;
    } input;
} StateCache;
extern StateCache state_cache;

/// State saved as part of the user settings
typedef struct {
    float zoom_sensitivity;
    float circle_dead_zone;
} StateSettings;
extern StateSettings state_settings;

float get_zoom_factor();

/// A pixel of a BGR8 framebuffer
typedef struct {
    u8 b;
    u8 g;
    u8 r;
} FramebufferPixel;

/// Framebuffer data
typedef struct {
    u16 width;
    u16 height;
    FramebufferPixel* buffer;
} Framebuffer;

FramebufferPixel* Framebuffer_get_pixel(Framebuffer self, u16 x, u16 y);

float get_circle_magnitude(circlePosition circle);

typedef enum {
    QUADRANT_UP = 0,
    QUADRANT_DOWN = 1,
    QUADRANT_LEFT = 2,
    QUADRANT_RIGHT = 3,
    QUADRANT_BOUNARY = 4,
} Quadrant;

/// Get the quadrant of a point
/// Up is -Y, left is -X
/// boundary_size is effectively doubled
Quadrant get_quadrant(s16 x, s16 y, s16 boundary_size);

float pythagoras(float x, float y);

#endif
