#include "state.h"
#include <math.h>
#include <stdlib.h>

void UndoEntry_free(UndoEntry entry);
void PixelChange_free(PixelChange* change);
u16 ColorEntry_alloc();
void ColorEntry_free(u16 index);

StateSave state_save;
StateCache state_cache;
StateSettings state_settings;

void initialize() {
    state_cache.image_size = 256;

    state_save.image = malloc(
        state_cache.image_size *
        state_cache.image_size *
        sizeof(u8)
    );
    for (u16 x = 0; x < state_cache.image_size; x++) {
        for (u16 y = 0; y < state_cache.image_size; y++) {
            state_save.image[x + y * state_cache.image_size] =
                x ^ y;
        }
    }
    state_save.colors.size = 8;
    state_save.colors.first_free = 0;
    state_save.colors.table = malloc(state_save.colors.size * sizeof(ColorEntry));
    for (u16 i = 1; i < state_save.colors.size; i++) {
        ColorEntry_free(i);
    }
    state_save.colors.table[0].display_index = 0;
    state_save.colors.table[0].as.present.r = 0x40;
    state_save.colors.table[0].as.present.g = 0x40;
    state_save.colors.table[0].as.present.b = 0xc0;

    state_cache.current_color = 255;
    state_cache.current_tool = TOOL_ZOOM;
    state_cache.current_menu = MENU_NONE;
    for (u8 i = 0; i < UNDO_BUFFER_SIZE; i++) {
        UndoEntry* entry = &state_cache.undo.buffer[i];
        entry->pixels_changed = NULL;
    }
    state_cache.undo.start = 0;
    state_cache.undo.end = 0;
    state_cache.undo.current = 0;
    state_cache.draw_view.x = -state_cache.image_size / 2;
    state_cache.draw_view.y = -state_cache.image_size / 2;
    state_cache.draw_view.zoom = 500;
    state_cache.input.last_use_tool = false;
    state_cache.input.last_touch.px = 0;
    state_cache.input.last_touch.py = 0;
    state_cache.input.drag_start.px = 0;
    state_cache.input.drag_start.py = 0;
    state_cache.input.last_circle.dx = 0;
    state_cache.input.last_circle.dy = 0;

    state_settings.zoom_sensitivity = 64.0;
    state_settings.circle_dead_zone = 25;
}

float get_zoom_factor() {
    return exp2(state_cache.draw_view.zoom / state_settings.zoom_sensitivity);
}

#define NEXT(x) ((x + 1) % UNDO_BUFFER_SIZE)

void undo() {
    if (state_cache.undo.current == state_cache.undo.start) {
        // No history to undo
        return;
    }
    state_cache.undo.current = (state_cache.undo.current - 1 + UNDO_BUFFER_SIZE)
        % UNDO_BUFFER_SIZE;
    // Revert action at current
    UndoEntry entry = state_cache.undo.buffer[state_cache.undo.current];
    for (
        PixelChange* pixel_change = entry.pixels_changed;
        pixel_change != NULL;
        pixel_change = pixel_change->next_change
    ) {
        state_save.image[
            pixel_change->x + pixel_change->y *
            state_cache.image_size
        ] = pixel_change->previous_color;
    }
}

void redo() {
    if (state_cache.undo.current == state_cache.undo.end) {
        // No history to redo
        return;
    }
    // Perform action at current
    UndoEntry entry = state_cache.undo.buffer[state_cache.undo.current];
    for (
        PixelChange* pixel_change = entry.pixels_changed;
        pixel_change != NULL;
        pixel_change = pixel_change->next_change
    ) {
        state_save.image[
            pixel_change->x + pixel_change->y *
            state_cache.image_size
        ] = entry.color;
    }
    // Advance history
    state_cache.undo.current = NEXT(state_cache.undo.current);
}

void start_action() {
    // Discard all history past the current point
    for (u8 i = state_cache.undo.current; i != state_cache.undo.end; i = NEXT(i)) {
        UndoEntry_free(state_cache.undo.buffer[i]);
    }
    state_cache.undo.end = state_cache.undo.current;
    // Initialize the new action entry
    UndoEntry* entry = &state_cache.undo.buffer[state_cache.undo.current];
    entry->color = state_cache.current_color;
    entry->pixels_changed = NULL;

}

void end_action() {
    // Advance history to add the newly completed action
    state_cache.undo.current = NEXT(state_cache.undo.current);
    state_cache.undo.end = state_cache.undo.current;
    // Ensure the next spot in the undo buffer is not in use, discarding the
    // oldest entry to free up space if needed
    if (NEXT(state_cache.undo.current) == state_cache.undo.start) {
        UndoEntry_free(state_cache.undo.buffer[state_cache.undo.start]);
        state_cache.undo.start = NEXT(state_cache.undo.start);
    }
}

void set_pixel(u16 x, u16 y) {
    // Check if the pixel will be changed
    u16 color = state_cache.current_color;
    u16 pixel = x + y * state_cache.image_size;
    u16 previous_color = state_save.image[pixel];
    if (color == previous_color) return;
    // Write change data
    PixelChange* change = malloc(sizeof(PixelChange));
    change->x = x;
    change->y = y;
    change->previous_color = previous_color;
    UndoEntry* entry = &state_cache.undo.buffer[state_cache.undo.current];
    change->next_change = entry->pixels_changed;
    entry->pixels_changed = change;
    // Actually plot the pixel
    state_save.image[pixel] = color;
}

void UndoEntry_free(UndoEntry entry) {
    PixelChange_free(entry.pixels_changed);
}

void PixelChange_free(PixelChange* change) {
    if (change == NULL) return;
    PixelChange_free(change->next_change);
    free(change);
}

u16 ColorEntry_alloc() {
    if (state_save.colors.first_free == 0) {
        state_save.colors.size += 8;
        state_save.colors.table = realloc(
            state_save.colors.table,
            state_save.colors.size * sizeof(ColorEntry)
        );
        for (u16 i = 1; i <= 8; i++) {
            ColorEntry_free(state_save.colors.size - i);
        }
    }

    u16 index = state_save.colors.first_free;
    state_save.colors.first_free = state_save.colors.table[index].as.absent.next_free;
    state_save.colors.table[index].display_index = index;

    return index;
}

void ColorEntry_free(u16 index) {
    state_save.colors.table[index].display_index = 0;
    state_save.colors.table[index].as.absent.next_free = state_save.colors.first_free;
    state_save.colors.first_free = index;
}
