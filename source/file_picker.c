#include "file_picker.h"
#include <dirent.h>
#include <stdlib.h>
#include <string.h>
#include "icon.h"
#include "state.h"

void render_file_picker(Framebuffer fb) {
    s16 y = -state_cache.file_picker.scroll;
    render_text(fb, 0, y, state_cache.file_picker.current_path);
    y += 16;
    for (size_t i = 0; i < state_cache.file_picker.count; i++) {
        render_text(fb, 0, y, state_cache.file_picker.entries[i]);
        y += 16;
    }
}

void file_picker_cd(char* name) {
    u8 slash_add = 1;
    if (
        state_cache.file_picker.current_path[0] == '/' &&
        state_cache.file_picker.current_path[1] == 0
    ) slash_add = 0;
    state_cache.file_picker.current_path = realloc(
        state_cache.file_picker.current_path,
        strlen(state_cache.file_picker.current_path) + slash_add
        + strlen(name) + 2
    );
    if (slash_add != 0) strcat(state_cache.file_picker.current_path, "/");
    strcat(state_cache.file_picker.current_path, name);
    file_picker_scan();
}

void file_picker_up() {
    size_t length = strlen(state_cache.file_picker.current_path);
    while (state_cache.file_picker.current_path[length] != '/') length--;
    if (length == 0) length = 1;
    state_cache.file_picker.current_path = realloc(
        state_cache.file_picker.current_path, length + 1
    );
    state_cache.file_picker.current_path[length] = 0;
    file_picker_scan();
}

void file_picker_scan() {
    for (size_t i = 0; i < state_cache.file_picker.count; i++) {
        free(state_cache.file_picker.entries[i]);
    }

    state_cache.file_picker.count = 0;
    struct dirent* entry = NULL;
    DIR* dir = opendir(state_cache.file_picker.current_path);
    if (dir != NULL) {
        while ((entry = readdir(dir))) {
            if (
                strcmp(entry->d_name, ".") == 0 ||
                strcmp(entry->d_name, "..") == 0
            ) continue;
            state_cache.file_picker.count++;
        }
        closedir(dir);
        dir = opendir(state_cache.file_picker.current_path);
    }

    state_cache.file_picker.entries = realloc(
        state_cache.file_picker.entries,
        sizeof(char*) * state_cache.file_picker.count
    );
    for (size_t i = 0; i < state_cache.file_picker.count; i++) {
        entry = readdir(dir);
        if (
            strcmp(entry->d_name, ".") == 0 ||
            strcmp(entry->d_name, "..") == 0
        ) {
            i--;
            continue;
        }
        state_cache.file_picker.entries[i] = malloc(strlen(entry->d_name) + 1);
        strcpy(state_cache.file_picker.entries[i], entry->d_name);
    }
    if (dir != NULL) closedir(dir);

    state_cache.file_picker.scroll = 0;
}
