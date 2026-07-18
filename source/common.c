#include "common.h"
#include <math.h>

state_save_t state_save;
state_cache_t state_cache;
state_settings_t state_settings;

float get_zoom_factor() {
    return exp2(state_cache.draw_view.zoom / state_settings.zoom_sensitivity);
}
