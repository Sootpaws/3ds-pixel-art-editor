#ifndef _H_PANEL_FILE_PICKER
#define _H_PANEL_FILE_PICKER

#include <stddef.h>
#include "../common.h"

typedef struct {
    char* current_path;
    char** entries;
    size_t count;
    u16 scroll;
} StateFilePicker;

void initialize_panel_file_picker();

/// Returns NULL normally, returns path string pointer on select
char* input_file_picker(
    touchPosition current_touch, bool touch_active, bool last_touch_active
);
void render_file_picker(Framebuffer fb);
void file_picker_cd(char* name);
void file_picker_up();
void file_picker_scan();

#endif
