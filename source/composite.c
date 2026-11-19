#include "composite.h"
#include "state.h"

Color image_color_at(u16 x, u16 y) {
    return state_save.colors.table[
        state_save.image[x + y * state_cache.image_size]
    ].as.present.color;
}
