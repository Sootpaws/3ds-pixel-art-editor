#include "state.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "panel/file_picker.h"

UndoEntry* UndoEntry_alloc();
void UndoEntry_free(UndoEntry entry);
void PixelChange_free(PixelChange* change);
void ColorEntry_alloc(u16 display_index, Color color);
void ColorEntry_move(u16 start_index, u16 end_index, bool slide);
void ColorEntry_free(u16 index);

StateSave state_save;
StateCache state_cache;
StateSettings state_settings;

void initialize() {
    state_cache.image_size = 32;

    state_save.image = malloc(
        state_cache.image_size *
        state_cache.image_size *
        sizeof(u8)
    );
    for (u16 x = 0; x < state_cache.image_size; x++) {
        for (u16 y = 0; y < state_cache.image_size; y++) {
            state_save.image[x + y * state_cache.image_size] = 1;
        }
    }
    state_save.colors.size = 8;
    state_save.colors.first_free = 0;
    state_save.colors.table = malloc(state_save.colors.size * sizeof(ColorEntry));
    for (u16 i = 5; i < state_save.colors.size; i++) {
        ColorEntry_free(i);
    }
    state_save.colors.table[0].display_index = 0;
    state_save.colors.table[0].as.present.color.r = 0;
    state_save.colors.table[0].as.present.color.g = 0;
    state_save.colors.table[0].as.present.color.b = 0;
    state_save.colors.table[1].display_index = 1;
    state_save.colors.table[1].as.present.color.r = 0xff;
    state_save.colors.table[1].as.present.color.g = 0xff;
    state_save.colors.table[1].as.present.color.b = 0xff;
    state_save.colors.table[2].display_index = 2;
    state_save.colors.table[2].as.present.color.r = 0xff;
    state_save.colors.table[2].as.present.color.g = 0;
    state_save.colors.table[2].as.present.color.b = 0;
    state_save.colors.table[3].display_index = 3;
    state_save.colors.table[3].as.present.color.r = 0;
    state_save.colors.table[3].as.present.color.g = 0xff;
    state_save.colors.table[3].as.present.color.b = 0;
    state_save.colors.table[4].display_index = 4;
    state_save.colors.table[4].as.present.color.r = 0;
    state_save.colors.table[4].as.present.color.g = 0;
    state_save.colors.table[4].as.present.color.b = 0xff;

    state_cache.current_color = 0;
    state_cache.current_tool = TOOL_ZOOM;
    state_cache.last_tool = TOOL_ZOOM;
    state_cache.undo.start = 0;
    state_cache.undo.end = 0;
    state_cache.undo.current = 0;
    state_cache.panel.color_editor.editor = EDITOR_HSV;
    state_cache.panel.colors.scroll = 0;
    state_cache.panel.file_picker.current_path = malloc(sizeof(char) * 2);
    strcpy(state_cache.panel.file_picker.current_path, "/");
    state_cache.panel.file_picker.entries = malloc(sizeof(char*) * 8);
    file_picker_scan();
    state_cache.panel.image.x = -state_cache.image_size / 2;
    state_cache.panel.image.y = -state_cache.image_size / 2;
    state_cache.panel.image.zoom = 500;
    state_cache.panel.menu.current = MENU_NONE;
    state_cache.input.last_use_key = false;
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
    return exp2(state_cache.panel.image.zoom / state_settings.zoom_sensitivity);
}

UI_Layout get_layout(Tool current_tool) {
    switch (current_tool) {
        case TOOL_ZOOM:
        case TOOL_FILL:
        case TOOL_DRAW:
        case TOOL_LINE:
        case TOOL_SAMPLE:
            return LAYOUT_IMAGE;
        case TOOL_EXPORT:
            return LAYOUT_EXPORT;
        case TOOL_COLOR_SLIDE:
        case TOOL_COLOR_COPY:
        case TOOL_COLOR_MOVE:
        case TOOL_COLOR_SELECT:
        case TOOL_COLOR_ADD:
        case TOOL_COLOR_REMOVE:
            return LAYOUT_COLOR;
        case TOOL_COLOR_EDIT:
            return LAYOUT_COLOR_EDIT;
    }
    return LAYOUT_IMAGE;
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
    switch (entry.action) {
        case ACTION_PIXELS:
            for (
                PixelChange* pixel_change = entry.as.pixels.changed;
                pixel_change != NULL;
                pixel_change = pixel_change->next_change
            ) {
                state_save.image[
                    pixel_change->x + pixel_change->y *
                    state_cache.image_size
                ] = pixel_change->previous_color;
            }
            break;
        case ACTION_COLOR_ALLOC:
            if (entry.as.color_alloc.is_free) {
                ColorEntry_alloc(
                    entry.as.color_alloc.index,
                    entry.as.color_alloc.color
                );
            } else {
                ColorEntry_free(color_at_display(entry.as.color_alloc.index));
            }
            break;
        case ACTION_COLOR_MOVE:
            ColorEntry_move(
                entry.as.color_move.end_index,
                entry.as.color_move.start_index,
                entry.as.color_move.slide
            );
            break;
        case ACTION_COLOR_EDIT:
            state_save.colors.table[entry.as.color_edit.index].as.present.color =
                entry.as.color_edit.old_color;
    }
}

void redo() {
    if (state_cache.undo.current == state_cache.undo.end) {
        // No history to redo
        return;
    }
    // Perform action at current
    UndoEntry entry = state_cache.undo.buffer[state_cache.undo.current];
    switch (entry.action) {
        case ACTION_PIXELS:
            for (
                PixelChange* pixel_change = entry.as.pixels.changed;
                pixel_change != NULL;
                pixel_change = pixel_change->next_change
            ) {
                state_save.image[
                    pixel_change->x + pixel_change->y *
                    state_cache.image_size
                ] = entry.as.pixels.color;
            }
            break;
        case ACTION_COLOR_ALLOC:
            if (entry.as.color_alloc.is_free) {
                ColorEntry_free(color_at_display(entry.as.color_alloc.index));
            } else {
                ColorEntry_alloc(
                    entry.as.color_alloc.index,
                    entry.as.color_alloc.color
                );
            }
            break;
        case ACTION_COLOR_MOVE:
            ColorEntry_move(
                entry.as.color_move.start_index,
                entry.as.color_move.end_index,
                entry.as.color_move.slide
            );
            break;
        case ACTION_COLOR_EDIT:
            state_save.colors.table[entry.as.color_edit.index].as.present.color =
                entry.as.color_edit.new_color;
    }
    // Advance history
    state_cache.undo.current = NEXT(state_cache.undo.current);
}

void start_action() {
    UndoEntry* entry = UndoEntry_alloc();
    entry->action = ACTION_PIXELS;
    entry->as.pixels.color = state_cache.current_color;
    entry->as.pixels.changed = NULL;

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
    entry->action = ACTION_PIXELS;
    change->next_change = entry->as.pixels.changed;
    entry->as.pixels.changed = change;
    // Actually plot the pixel
    state_save.image[pixel] = color;
}

void add_color(u16 display_index) {
    if (display_index == 0 || color_at_display(display_index) != 0) return;
    ColorEntry* current_color = &state_save.colors.table[state_cache.current_color];
    UndoEntry* entry = UndoEntry_alloc();
    end_action();
    entry->action = ACTION_COLOR_ALLOC;
    entry->as.color_alloc.is_free = false;
    entry->as.color_alloc.color = current_color->as.present.color;
    entry->as.color_alloc.index = display_index;
    ColorEntry_alloc(display_index, current_color->as.present.color);
}

void remove_color(u16 display_index) {
    if (display_index == 0) return;
    u16 index = color_at_display(display_index);
    if (index == 0) return;
    for (u16 x = 0; x < state_cache.image_size; x++) {
        for (u16 y = 0; y < state_cache.image_size; y++) {
            if (state_save.image[x + y * state_cache.image_size] == index) return;
        }
    }
    ColorEntry* old_color = &state_save.colors.table[index];
    UndoEntry* entry = UndoEntry_alloc();
    end_action();
    entry->action = ACTION_COLOR_ALLOC;
    entry->as.color_alloc.is_free = true;
    entry->as.color_alloc.color = old_color->as.present.color;
    entry->as.color_alloc.index = display_index;
    if (state_cache.current_color == index) state_cache.current_color = 0;
    ColorEntry_free(index);
}

void move_color(u16 start_index, u16 end_index, bool slide) {
    if (
        start_index == 0 ||
        end_index == 0 ||
        color_at_display(start_index) == 0 ||
        start_index == end_index
    ) return;
    UndoEntry* entry = UndoEntry_alloc();
    end_action();
    entry->action = ACTION_COLOR_MOVE;
    entry->as.color_move.start_index = start_index;
    entry->as.color_move.end_index = end_index;
    entry->as.color_move.slide = slide;
    ColorEntry_move(start_index, end_index, slide);
}

void edit_color_start(u16 index) {
    UndoEntry* entry = UndoEntry_alloc();
    entry->action = ACTION_COLOR_EDIT;
    entry->as.color_edit.index = index;
    entry->as.color_edit.old_color = state_save.colors.table[index].as.present.color;
}

void edit_color_end() {
    UndoEntry* entry = &state_cache.undo.buffer[state_cache.undo.current];
    entry->as.color_edit.new_color =
        state_save.colors.table[entry->as.color_edit.index].as.present.color;
    end_action();
}

// This does not handle entry 0!
u16 color_at_display(u16 display_index) {
    for (u16 i = 0; i < state_save.colors.size; i++) {
        if (state_save.colors.table[i].display_index == display_index) return i;
    }
    return 0;
}

UndoEntry* UndoEntry_alloc() {
    // Discard all history past the current point
    for (u8 i = state_cache.undo.current; i != state_cache.undo.end; i = NEXT(i)) {
        UndoEntry_free(state_cache.undo.buffer[i]);
    }
    state_cache.undo.end = state_cache.undo.current;
    // Return the allocated entry
    return &state_cache.undo.buffer[state_cache.undo.current];
}

void UndoEntry_free(UndoEntry entry) {
    switch (entry.action) {
        case ACTION_PIXELS:
            PixelChange_free(entry.as.pixels.changed);
            break;
        case ACTION_COLOR_ALLOC:
        case ACTION_COLOR_MOVE:
        case ACTION_COLOR_EDIT:
            break;
    }
}

void PixelChange_free(PixelChange* change) {
    if (change == NULL) return;
    PixelChange_free(change->next_change);
    free(change);
}

void ColorEntry_alloc(u16 display_index, Color color) {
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
    state_save.colors.table[index].display_index = display_index;
    state_save.colors.table[index].as.present.color = color;
}

void ColorEntry_move(u16 start_index, u16 end_index, bool slide) {
    if (slide) {
        s16 delta = end_index - start_index;
        u16 max_display = 0;
        for (u16 i = 0; i < state_save.colors.size; i++) {
            u16 display = state_save.colors.table[i].display_index;
            if (display > max_display) max_display = display;
        }
        if (delta > 0) {
            for (u16 i = max_display; i >= start_index; i--) {
                u16 index = color_at_display(i);
                if (index != 0) {
                    state_save.colors.table[index].display_index += delta;
                }
            }
        } else {
            for (u16 i = start_index; i <= max_display; i++) {
                u16 index = color_at_display(i);
                if (index != 0) {
                    state_save.colors.table[index].display_index += delta;
                }
            }
        }
    } else {
        u16 start_data = color_at_display(start_index);
        u16 end_data = color_at_display(end_index);
        state_save.colors.table[start_data].display_index = end_index;
        if (end_data != 0) {
            state_save.colors.table[end_data].display_index = start_index;
        }
    }
}

void ColorEntry_free(u16 index) {
    state_save.colors.table[index].display_index = 0;
    state_save.colors.table[index].as.absent.next_free = state_save.colors.first_free;
    state_save.colors.first_free = index;
}
