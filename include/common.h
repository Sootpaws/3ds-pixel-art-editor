#ifndef _H_COMMON
#define _H_COMMON

#include <3ds.h>

/// State saved as part of the current image
typedef struct {
    u8* image;
} state_save_t;
extern state_save_t state_save;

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

    touchPosition last_touch;
} state_cache_t;
extern state_cache_t state_cache;

/// State saved as part of the user settings
typedef struct {
    float zoom_sensitivity;
} state_settings_t;
extern state_settings_t state_settings;

typedef struct {
    u8 b;
    u8 g;
    u8 r;
} FB_Pixel;

float get_zoom_factor();

#endif
