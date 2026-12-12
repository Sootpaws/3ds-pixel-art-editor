#ifndef _H_PANEL
#define _H_PANEL

#include "color_editor/mod.h"
#include "colors.h"
#include "file_picker.h"
#include "image.h"
#include "menu.h"

typedef struct {
    StateColorEditor color_editor;
    StateColors colors;
    StateFilePicker file_picker;
    StateImage image;
    StateMenu menu;
} StatePanel;

void initialize_panel();
void render();

#endif
