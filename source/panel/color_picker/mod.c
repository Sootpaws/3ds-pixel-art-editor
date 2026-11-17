#include "../../common.h"
#include "../../icon.h"
#include "../../state.h"

#define PICKER_SIZE 16
#define PICKER_BORDER 32
#define ROW_HEIGHT 48

Color input_editor_hex(
    Color current_color,
    touchPosition current_touch
) {
    if (
        current_touch.px < PICKER_BORDER ||
        current_touch.py < PICKER_BORDER
    ) return current_color;
    u8 x_index = (current_touch.px - PICKER_BORDER) / PICKER_SIZE;
    u8 y_group = (current_touch.py - PICKER_BORDER) / ROW_HEIGHT;
    u8 y_index = (current_touch.py - PICKER_BORDER) % ROW_HEIGHT / PICKER_SIZE;
    if (x_index >= 16 || y_group >= 4 || y_index >= 2) return current_color;
    u8 mask = 0x0f << (4 * y_index);
    u8 value = (x_index << 4) >> (4 * y_index);
    u8* component;
    if (y_group == 0) component = &current_color.r;
    if (y_group == 1) component = &current_color.g;
    if (y_group == 2) component = &current_color.b;
    if (y_group == 3) component = &current_color.r;
    *component &= mask;
    *component |= value;
    return current_color;
}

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
            render_hex_picker(
                fb, PICKER_BORDER,
                PICKER_BORDER + ROW_HEIGHT * ci + PICKER_SIZE * bi,
                value
            );
        }
    }
}
