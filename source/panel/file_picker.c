#include "file_picker.h"
#include <dirent.h>
#include <stdlib.h>
#include <string.h>
#include "../icon.h"
#include "../state.h"

#define LENGTH_MAX (SCREEN_BOTTOM_WIDTH / 16 - 4)

#define self state_cache.panel.file_picker

void initialize_panel_file_picker() {
    self.current_path = malloc(sizeof(char) * 2);
    strcpy(self.current_path, "/");
    self.entries = malloc(sizeof(char*) * 8);
    file_picker_scan();
}

char* input_file_picker(
    touchPosition current_touch, bool touch_active, bool last_touch_active
) {
    if (touch_active && !last_touch_active) {
        u16 index = current_touch.py + self.scroll;
        if (index < 32) {
            if (current_touch.px < 32) {
                file_picker_up();
            } else if (current_touch.px > SCREEN_BOTTOM_WIDTH - 32) {
                return self.current_path;
            } else {
                file_picker_cd(prompt_text("Extend path"));
            }
        } else {
            index = (index - 32) / 16;
            if (index < self.count) {
                file_picker_cd(self.entries[index]);
            }
        }
    }
    return NULL;
}

void render_file_picker(Framebuffer fb) {
    s16 y = -self.scroll;
    char* current_path = self.current_path;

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
    for (size_t i = 0; i < self.count; i++) {
        render_text(fb, 0, y, self.entries[i]);
        y += 16;
    }
}

void file_picker_cd(char* name) {
    u8 slash_add = 1;
    if (self.current_path[0] == '/' && self.current_path[1] == 0) slash_add = 0;
    self.current_path = realloc(
        self.current_path,
        strlen(self.current_path) + slash_add + strlen(name) + 2
    );
    if (slash_add != 0) strcat(self.current_path, "/");
    strcat(self.current_path, name);
    file_picker_scan();
}

void file_picker_up() {
    size_t length = strlen(self.current_path);
    while (self.current_path[length] != '/') length--;
    if (length == 0) length = 1;
    self.current_path = realloc(self.current_path, length + 1);
    self.current_path[length] = 0;
    file_picker_scan();
}

void file_picker_scan() {
    for (size_t i = 0; i < self.count; i++) {
        free(self.entries[i]);
    }

    self.count = 0;
    struct dirent* entry = NULL;
    DIR* dir = opendir(self.current_path);
    if (dir != NULL) {
        while ((entry = readdir(dir))) {
            if (
                strcmp(entry->d_name, ".") == 0 ||
                strcmp(entry->d_name, "..") == 0
            ) continue;
            self.count++;
        }
        closedir(dir);
        dir = opendir(self.current_path);
    }

    self.entries = realloc(self.entries, sizeof(char*) * self.count);
    for (size_t i = 0; i < self.count; i++) {
        entry = readdir(dir);
        if (
            strcmp(entry->d_name, ".") == 0 ||
            strcmp(entry->d_name, "..") == 0
        ) {
            i--;
            continue;
        }
        self.entries[i] = malloc(strlen(entry->d_name) + 1);
        strcpy(self.entries[i], entry->d_name);
    }
    if (dir != NULL) closedir(dir);

    self.scroll = 0;
}
