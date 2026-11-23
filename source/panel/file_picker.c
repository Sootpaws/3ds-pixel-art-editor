#include "file_picker.h"
#include <dirent.h>
#include <stdlib.h>
#include <string.h>
#include "../icon.h"
#include "../state.h"

#define LENGTH_MAX (SCREEN_BOTTOM_WIDTH / 16 - 4)

char* input_file_picker(
    touchPosition current_touch, bool touch_active, bool last_touch_active
) {
    if (touch_active && !last_touch_active) {
        u16 index = current_touch.py + state_cache.panel.file_picker.scroll;
        if (index < 32) {
            if (current_touch.px < 32) {
                file_picker_up();
            } else if (current_touch.px > SCREEN_BOTTOM_WIDTH - 32) {
                return state_cache.panel.file_picker.current_path;
            } else {
                file_picker_cd(prompt_text("Extend path"));
            }
        } else {
            index = (index - 32) / 16;
            if (index < state_cache.panel.file_picker.count) {
                file_picker_cd(state_cache.panel.file_picker.entries[index]);
            }
        }
    }
    return NULL;
}

void render_file_picker(Framebuffer fb) {
    s16 y = -state_cache.panel.file_picker.scroll;
    char* current_path = state_cache.panel.file_picker.current_path;

    // Prioritize displaying end of path when too long
    size_t current_length = strlen(current_path);
    if (current_length > LENGTH_MAX) {
        current_path += current_length - LENGTH_MAX;
    }

    // Render current path and buttons
    for (u16 ry = 0; ry < y + 32; ry++) {
        for (u16 rx = 0; rx < SCREEN_BOTTOM_WIDTH; rx++) {
            FramebufferPixel* pixel = Framebuffer_get_pixel(fb, rx, ry);
            pixel->r = 0xa0;
            pixel->g = 0xa0;
            pixel->b = 0xa0;
        }
    }
    render_icon(fb, 0, y, &icon_file_up);
    render_text(fb, 32, y + 8, current_path);
    render_icon(fb, SCREEN_BOTTOM_WIDTH - 32, y, &icon_file_use);
    y += 32;

    // Render contents
    for (size_t i = 0; i < state_cache.panel.file_picker.count; i++) {
        render_text(fb, 0, y, state_cache.panel.file_picker.entries[i]);
        y += 16;
    }
}

void file_picker_cd(char* name) {
    u8 slash_add = 1;
    if (
        state_cache.panel.file_picker.current_path[0] == '/' &&
        state_cache.panel.file_picker.current_path[1] == 0
    ) slash_add = 0;
    state_cache.panel.file_picker.current_path = realloc(
        state_cache.panel.file_picker.current_path,
        strlen(state_cache.panel.file_picker.current_path) + slash_add
        + strlen(name) + 2
    );
    if (slash_add != 0) strcat(state_cache.panel.file_picker.current_path, "/");
    strcat(state_cache.panel.file_picker.current_path, name);
    file_picker_scan();
}

void file_picker_up() {
    size_t length = strlen(state_cache.panel.file_picker.current_path);
    while (state_cache.panel.file_picker.current_path[length] != '/') length--;
    if (length == 0) length = 1;
    state_cache.panel.file_picker.current_path = realloc(
        state_cache.panel.file_picker.current_path, length + 1
    );
    state_cache.panel.file_picker.current_path[length] = 0;
    file_picker_scan();
}

void file_picker_scan() {
    for (size_t i = 0; i < state_cache.panel.file_picker.count; i++) {
        free(state_cache.panel.file_picker.entries[i]);
    }

    state_cache.panel.file_picker.count = 0;
    struct dirent* entry = NULL;
    DIR* dir = opendir(state_cache.panel.file_picker.current_path);
    if (dir != NULL) {
        while ((entry = readdir(dir))) {
            if (
                strcmp(entry->d_name, ".") == 0 ||
                strcmp(entry->d_name, "..") == 0
            ) continue;
            state_cache.panel.file_picker.count++;
        }
        closedir(dir);
        dir = opendir(state_cache.panel.file_picker.current_path);
    }

    state_cache.panel.file_picker.entries = realloc(
        state_cache.panel.file_picker.entries,
        sizeof(char*) * state_cache.panel.file_picker.count
    );
    for (size_t i = 0; i < state_cache.panel.file_picker.count; i++) {
        entry = readdir(dir);
        if (
            strcmp(entry->d_name, ".") == 0 ||
            strcmp(entry->d_name, "..") == 0
        ) {
            i--;
            continue;
        }
        state_cache.panel.file_picker.entries[i] = malloc(strlen(entry->d_name) + 1);
        strcpy(state_cache.panel.file_picker.entries[i], entry->d_name);
    }
    if (dir != NULL) closedir(dir);

    state_cache.panel.file_picker.scroll = 0;
}
