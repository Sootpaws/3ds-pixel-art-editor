#include "state.h"
#include <math.h>

StateSave state_save;
StateCache state_cache;
StateSettings state_settings;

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
}

void redo() {
    if (state_cache.undo.current == state_cache.undo.end) {
        // No history to redo
        return;
    }
    // Perform action at current
    //
    state_cache.undo.current = NEXT(state_cache.undo.current);
}

void start_action() {
    // Discard all history past the current point
    state_cache.undo.end = state_cache.undo.current;
    // Initialize the new action entry
}

void end_action() {
    // Advance history to add the newly completed action
    state_cache.undo.current = NEXT(state_cache.undo.current);
    state_cache.undo.end = state_cache.undo.current;
    // Ensure the next spot in the undo buffer is not in use, discarding the
    // oldest entry to free up space if needed
    if (NEXT(state_cache.undo.current) == state_cache.undo.start) {
        state_cache.undo.start = NEXT(state_cache.undo.start);
    }
}

#undef NEXT
