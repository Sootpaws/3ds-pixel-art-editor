#include "icon.h"

void render_icon(Framebuffer fb, u16 x, u16 y, u32 (*icon)[32]) {
    for (u8 rx = 0; rx < 32; rx++) {
        for (u8 ry = 0; ry < 32; ry++) {
            if (((*icon)[ry] & (1 << (31 - rx))) != 0) {
                FramebufferPixel* pixel = Framebuffer_get_pixel(
                    fb, x + rx, y + ry
                );
                pixel->r = 0xff;
                pixel->g = 0xff;
                pixel->b = 0xff;
            }
        }
    }
}

void render_character(Framebuffer fb, u16 x, u16 y, u16 (*character)[16]) {
    for (u8 rx = 0; rx < 16; rx++) {
        for (u8 ry = 0; ry < 16; ry++) {
            if (((*character)[ry] & (1 << (15 - rx))) != 0) {
                FramebufferPixel* pixel = Framebuffer_get_pixel(
                    fb, x + rx, y + ry
                );
                pixel->r = 0xff;
                pixel->g = 0xff;
                pixel->b = 0xff;
            }
        }
    }
}

u32 icon_placeholder[32] = {
    0b00000000000000000000000000000000,
    0b01111111111111111111111111111110,
    0b01000000000000000000000000000010,
    0b01000000000000000000000000000010,
    0b01000000000000000000000000000010,
    0b01000000000000000000000000000010,
    0b01000000000000000000000000000010,
    0b01000000000000000000000000000010,
    0b01000000000000000000000000000010,
    0b01000000000000000000000000000010,
    0b01000000000000000000000000000010,
    0b01000000000000000000000000000010,
    0b01000000000000000000000000000010,
    0b01000000000000000000000000000010,
    0b01000000000000000000000000000010,
    0b01000000000000000000000000000010,
    0b01000000000000000000000000000010,
    0b01000000000000000000000000000010,
    0b01000000000000000000000000000010,
    0b01000000000000000000000000000010,
    0b01000000000000000000000000000010,
    0b01000000000000000000000000000010,
    0b01000000000000000000000000000010,
    0b01000000000000000000000000000010,
    0b01000000000000000000000000000010,
    0b01000000000000000000000000000010,
    0b01000000000000000000000000000010,
    0b01000000000000000000000000000010,
    0b01000000000000000000000000000010,
    0b01000000000000000000000000000010,
    0b01111111111111111111111111111110,
    0b00000000000000000000000000000000,
};

u16 character_0[16] = {
    0x0000, 0x0000, 0x0ff0, 0x1ff8, 0x1838, 0x1858, 0x1858, 0x1898,
    0x1918, 0x1a18, 0x1a18, 0x1c18, 0x1ff8, 0x0ff0, 0x0000, 0x0000,
};

u16 character_1[16] = {
    0x0000, 0x0000, 0x00c0, 0x03c0, 0x0fc0, 0x0cc0, 0x00c0, 0x00c0,
    0x00c0, 0x00c0, 0x00c0, 0x00c0, 0x0ff0, 0x0ff0, 0x0000, 0x0000,
};

u16 character_2[16] = {
    0x0000, 0x0000, 0x0fe0, 0x0ff0, 0x0030, 0x0030, 0x0030, 0x07f0,
    0x0fe0, 0x0c00, 0x0c00, 0x0c00, 0x0ff0, 0x07f0, 0x0000, 0x0000,
};

u16 character_3[16] = {
    0x0000, 0x0000, 0x0fe0, 0x0ff0, 0x0030, 0x0030, 0x0030, 0x07f0,
    0x07f0, 0x0030, 0x0030, 0x0030, 0x0ff0, 0x0fe0, 0x0000, 0x0000,
};

u16 character_4[16] = {
    0x0000, 0x0000, 0x0c30, 0x0c30, 0x0c30, 0x0c30, 0x0c30, 0x0ff0,
    0x07f0, 0x0030, 0x0030, 0x0030, 0x0030, 0x0030, 0x0000, 0x0000,
};

u16 character_5[16] = {
    0x0000, 0x0000, 0x07f0, 0x0ff0, 0x0c00, 0x0c00, 0x0c00, 0x0fe0,
    0x07f0, 0x0030, 0x0030, 0x0030, 0x0ff0, 0x0fe0, 0x0000, 0x0000,
};

u16 character_6[16] = {
    0x0000, 0x0000, 0x03e0, 0x07e0, 0x0e00, 0x0c00, 0x0c00, 0x0fe0,
    0x0ff0, 0x0c30, 0x0c30, 0x0c30, 0x0ff0, 0x07e0, 0x0000, 0x0000,
};

u16 character_7[16] = {
    0x0000, 0x0000, 0x0ff0, 0x0ff0, 0x0030, 0x0030, 0x0060, 0x0060,
    0x0060, 0x0060, 0x00c0, 0x00c0, 0x00c0, 0x00c0, 0x0000, 0x0000,
};

u16 character_8[16] = {
    0x0000, 0x0000, 0x07e0, 0x0ff0, 0x0c30, 0x0c30, 0x0c30, 0x07e0,
    0x07e0, 0x0c30, 0x0c30, 0x0c30, 0x0ff0, 0x07e0, 0x0000, 0x0000,
};

u16 character_9[16] = {
    0x0000, 0x0000, 0x07e0, 0x0ff0, 0x0c30, 0x0c30, 0x0c30, 0x0ff0,
    0x07f0, 0x0030, 0x0030, 0x0030, 0x07f0, 0x07e0, 0x0000, 0x0000,
};

u16 character_A[16] = {
    0x0000, 0x0000, 0x0180, 0x03c0, 0x07e0, 0x0e70, 0x0c30, 0x0c30,
    0x0ff0, 0x0ff0, 0x0c30, 0x0c30, 0x0c30, 0x0c30, 0x0000, 0x0000,
};

u16 character_B[16] = {
    0x0000, 0x0000, 0x0fe0, 0x0ff0, 0x0c30, 0x0c30, 0x0c30, 0x0fe0,
    0x0fe0, 0x0c30, 0x0c30, 0x0c30, 0x0ff0, 0x0fe0, 0x0000, 0x0000,
};

u16 character_C[16] = {
    0x0000, 0x0000, 0x07f0, 0x0ff0, 0x0c00, 0x0c00, 0x0c00, 0x0c00,
    0x0c00, 0x0c00, 0x0c00, 0x0c00, 0x0ff0, 0x07f0, 0x0000, 0x0000,
};

u16 character_D[16] = {
    0x0000, 0x0000, 0x0fe0, 0x0ff0, 0x0c30, 0x0c30, 0x0c30, 0x0c30,
    0x0c30, 0x0c30, 0x0c30, 0x0c30, 0x0ff0, 0x0fe0, 0x0000, 0x0000,
};

u16 character_E[16] = {
    0x0000, 0x0000, 0x07f0, 0x0ff0, 0x0c00, 0x0c00, 0x0c00, 0x0ff0,
    0x0ff0, 0x0c00, 0x0c00, 0x0c00, 0x0ff0, 0x07f0, 0x0000, 0x0000,
};

u16 character_F[16] = {
    0x0000, 0x0000, 0x07f0, 0x0ff0, 0x0c00, 0x0c00, 0x0c00, 0x0ff0,
    0x0ff0, 0x0c00, 0x0c00, 0x0c00, 0x0c00, 0x0c00, 0x0000, 0x0000,
};

// I hate C type syntax
u32 (*icon_tool[11])[32] = {
    &icon_placeholder, // icon_zoom,
    &icon_placeholder, // icon_draw,
    &icon_placeholder, // icon_line,
    &icon_placeholder, // icon_sample,
    &icon_placeholder, // icon_color_slide,
    &icon_placeholder, // icon_color_edit,
    &icon_placeholder, // icon_color_copy,
    &icon_placeholder, // icon_color_select,
    &icon_placeholder, // icon_color_move,
    &icon_placeholder, // icon_color_add,
    &icon_placeholder, // icon_color_remove
};

u16 (*character_hex[16])[16] = {
    &character_0,
    &character_1,
    &character_2,
    &character_3,
    &character_4,
    &character_5,
    &character_6,
    &character_7,
    &character_8,
    &character_9,
    &character_A,
    &character_B,
    &character_C,
    &character_D,
    &character_E,
    &character_F,
};
