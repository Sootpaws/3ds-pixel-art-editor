#include "icon.h"
#include "state.h"

#define STATUS_SIZE 32
#define STATUS_LEFT (SCREEN_TOP_WIDTH - STATUS_SIZE)
#define ITEM_GAP 4
#define BATTERY_Y ITEM_GAP
#define UNDO_Y (BATTERY_Y + 8 * 2 + ITEM_GAP)
#define TOOL_Y (UNDO_Y + 7 * 2 * 3 + ITEM_GAP)

void render_battery(Framebuffer fb, u16 x, u16 y);
void render_undo(Framebuffer fb, u16 x, u16 y);

void render_info(Framebuffer fb) {
    for (u16 x = STATUS_LEFT; x < SCREEN_TOP_WIDTH; x++) {
        for (u16 y = 0; y < SCREEN_HEIGHT; y++) {
            FramebufferPixel* pixel = Framebuffer_get_pixel(fb, x, y);
            pixel->r = 0xa0;
            pixel->g = 0xa0;
            pixel->b = 0xa0;
        }
    }
    render_battery(fb, STATUS_LEFT + 3, BATTERY_Y);
    render_undo(fb, STATUS_LEFT + 4, UNDO_Y);
    render_icon(fb, STATUS_LEFT, TOOL_Y, icon_tool[state_cache.current_tool]);
}

void render_battery(Framebuffer fb, u16 x, u16 y) {
    u8 level = battery_level();
    for (u8 i = 0; i < 100; i++) {
        u8 rx = 12 - i / 8;
        u8 ry = 7 - i % 8;
        if (rx == 0) ry -= 2;
        for (u8 px = 0; px < 2; px++) {
            for (u8 py = 0; py < 2; py++) {
                FramebufferPixel* pixel = Framebuffer_get_pixel(
                    fb, x + rx * 2 + px, y + ry * 2 + py
                );
                u8 c = 0;
                if (i + 1 <= level) {
                    c = 0xff;
                }
                pixel->r = c;
                pixel->g = c;
                pixel->b = c;
            }
        }
    }
}

void render_undo(Framebuffer fb, u16 x, u16 y) {
    u8 current = (state_cache.undo.current + 64 - state_cache.undo.start) % 64;
    u8 end = (state_cache.undo.end + 64 - state_cache.undo.start) % 64;
    for (u8 i = 0; i < 63; i++) {
        u8 rx = i % 9;
        u8 ry = i / 9 * 2;
        if (rx == 8) {
            rx -= 1;
            ry += 1;
        }
        if (i / 9 % 2 == 0) {
            rx = 7 - rx;
        }
        for (u8 px = 0; px < 3; px++) {
            for (u8 py = 0; py < 3; py++) {
                FramebufferPixel* pixel = Framebuffer_get_pixel(
                    fb, x + rx * 3 + px, y + ry * 3 + py
                );
                u8 c = 0;
                if (62 - i < current) {
                    c = 0x80;
                } else if (62 - i == current) {
                    c = 0xff;
                } else if (62 - i <= end) {
                    c = 0xc0;
                }
                pixel->r = c;
                pixel->g = c;
                pixel->b = c;
            }
        }
    }
}
