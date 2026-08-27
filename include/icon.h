#ifndef _H_ICON
#define _H_ICON

#include "common.h"

void render_icon(Framebuffer fb, u16 x, u16 y, u32 (*icon)[32]);

extern u32 (*icon_tool[11])[32];

#endif
