#include "state.h"
#include <math.h>

StateSave state_save;
StateCache state_cache;
StateSettings state_settings;

float get_zoom_factor() {
    return exp2(state_cache.draw_view.zoom / state_settings.zoom_sensitivity);
}
