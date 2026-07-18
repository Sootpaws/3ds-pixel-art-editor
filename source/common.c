#include "common.h"
#include <math.h>

FramebufferPixel* Framebuffer_get_pixel(Framebuffer self, u16 x, u16 y) {
    return &self.buffer[(self.height - 1 - y) + x * self.height];
}

StateSave state_save;
StateCache state_cache;
StateSettings state_settings;

float get_zoom_factor() {
    return exp2(state_cache.draw_view.zoom / state_settings.zoom_sensitivity);
}
