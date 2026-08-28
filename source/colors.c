#include "colors.h"
#include "icon.h"
#include "state.h"

#define BORDER_MAIN_END (COLOR_BORDER - 1)
#define BORDER_FRAME_START (COLOR_SIZE - COLOR_BORDER)
#define BORDER_MAIN_START (BORDER_FRAME_START + 1)

void render_colors(Framebuffer fb) {
    u16 colors_per_row = fb.width / COLOR_SIZE;
    for (u16 i = 0; i < state_save.colors.size; i++) {
        ColorEntry* entry = &state_save.colors.table[i];
        if (i > 0 && entry->display_index == 0) {
            continue;
        }
        u16 start_x = entry->display_index % colors_per_row * COLOR_SIZE;
        u16 start_y = entry->display_index / colors_per_row * COLOR_SIZE;
        bool active = state_cache.current_color == i;
        for (u8 x = 0; x < COLOR_SIZE; x++) {
            for (u8 y = 0; y < COLOR_SIZE; y++) {
                FramebufferPixel* pixel = Framebuffer_get_pixel(
                    fb, x + start_x, y + start_y
                );
                Color color;
                if (
                    x < BORDER_MAIN_END || y < BORDER_MAIN_END ||
                    x >= BORDER_MAIN_START || y >= BORDER_MAIN_START
                ) {
                    if (active) {
                        color.r = 0xff;
                        color.g = 0xff;
                        color.b = 0xff;
                    } else {
                        color.r = 0xa0;
                        color.g = 0xa0;
                        color.b = 0xa0;
                    }
                } else if (
                    x < COLOR_BORDER || y < COLOR_BORDER ||
                    x >= BORDER_FRAME_START || y >= BORDER_FRAME_START
                ) {
                    color.r = 0x00;
                    color.g = 0x00;
                    color.b = 0x00;
                } else {
                    color = entry->as.present.color;
                }
                pixel->r = color.r;
                pixel->g = color.g;
                pixel->b = color.b;
            }
        }
    }
}

#define PICKER_SIZE 16

void render_hex_picker(Framebuffer fb, u16 x, u16 y, u8 value) {
    for (u8 i = 0; i < PICKER_SIZE; i++) {
        u16 start_x = x + i * PICKER_SIZE;
        for (u8 rx = 0; rx < PICKER_SIZE; rx++) {
            for (u8 ry = 0; ry < PICKER_SIZE; ry++) {
                FramebufferPixel* pixel = Framebuffer_get_pixel(
                    fb, start_x + rx, y + ry
                );
                u8 c = 0x00;
                if (i == value) c = 0x80;
                if (
                    rx == 0 || rx == PICKER_SIZE - 1 ||
                    ry == 0 || ry == PICKER_SIZE - 1
                ) {
                    c = 0xa0;
                }
                pixel->r = c;
                pixel->g = c;
                pixel->b = c;
            }
        }
        render_character(fb, start_x, y, character_hex[i]);
    }
}

void render_editor_hex(Framebuffer fb) {
    Color current_color = state_save.colors.table[
        state_cache.current_color
    ].as.present.color;
    for (u8 ci = 0; ci < 4; ci++) {
        for (u8 bi = 0; bi < 2; bi++) {
            u8 value;
            if (ci == 0) value = current_color.r;
            if (ci == 1) value = current_color.g;
            if (ci == 2) value = current_color.b;
            if (ci == 3) value = current_color.r; // Replace with a
            if (bi == 0) value = value >> 4;
            if (bi == 1) value = value & 0x0f;
            render_hex_picker(fb, 32, 32 + 48 * ci + 16 * bi, value);
        }
    }
}
