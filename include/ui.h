#ifndef _H_UI
#define _H_UI

#include "common.h"

typedef enum {
    MENU_NONE,
    MENU_TOOLS,
} Menu;

void render_tool_menu(Framebuffer fb);

#endif
