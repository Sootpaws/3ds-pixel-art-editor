#ifndef _H_PANEL_IMAGE
#define _H_PANEL_IMAGE

#include "../common.h"

typedef struct {
    float x;
    float y;
    /// Raw zoom accumulator, use get_zoom_factor for the
    /// actual scaling factor
    u32 zoom;
} StateImage;

void initialize_panel_image();

void render_image(Framebuffer fb);

#endif
