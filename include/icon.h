#ifndef _H_ICON
#define _H_ICON

#include "common.h"

void render_icon(Framebuffer fb, u16 x, u16 y, u32 (*icon)[32]);
void render_character(Framebuffer fb, u16 x, u16 y, u16 (*character)[16]);
void render_text(Framebuffer fb, u16 x, u16 y, char* string);

extern u32 icon_file_up[32];
extern u32 icon_file_use[32];

extern u32 (*icon_tool[12])[32];
extern u32 (*icon_menu[4][8])[32];

extern u16 (*character_ascii[95])[16];
extern u16 (*character_hex[16])[16];

#endif
