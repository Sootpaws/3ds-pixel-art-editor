#include "../icon.h"
#include "../state.h"

/// Width of the status panel
#define STATUS_SIZE 32
/// Left edge of the status panel
#define STATUS_LEFT (SCREEN_TOP_WIDTH - STATUS_SIZE)
/// Gap between items
#define ITEM_GAP 4

/// Scaling for various items
#define BATTERY_SCALE 2
#define UNDO_SCALE 3

/// Sizes of each item
#define BATTERY_SIZE (8 * BATTERY_SCALE)
#define UNDO_SIZE (7 * 2 * UNDO_SCALE)
#define TOOL_SIZE 32
#define PIXEL_SIZE 32

/// Top edge of each item
#define BATTERY_Y ITEM_GAP
#define UNDO_Y (BATTERY_Y + BATTERY_SIZE + ITEM_GAP)
#define TOOL_Y (UNDO_Y + UNDO_SIZE + ITEM_GAP)
#define PIXEL_Y (TOOL_Y + TOOL_SIZE + ITEM_GAP)

static void render_battery(Framebuffer fb, u16 x, u16 y);
static void render_undo(Framebuffer fb, u16 x, u16 y);
static void render_pixel_size(Framebuffer fb, u16 x, u16 y);

void render_info(Framebuffer fb) {
    // Fill background
    for (u16 x = STATUS_LEFT; x < SCREEN_TOP_WIDTH; x++) {
        for (u16 y = 0; y < SCREEN_HEIGHT; y++) {
            FramebufferPixel* pixel = Framebuffer_get_pixel(fb, x, y);
            pixel->r = 0xa0;
            pixel->g = 0xa0;
            pixel->b = 0xa0;
        }
    }

    // Render items
    render_battery(fb, STATUS_LEFT + 3, BATTERY_Y);
    render_undo(fb, STATUS_LEFT + 4, UNDO_Y);
    render_icon(fb, STATUS_LEFT, TOOL_Y, icon_tool[state_cache.current_tool]);
    render_pixel_size(fb, STATUS_LEFT, PIXEL_Y);
}

static void render_battery(Framebuffer fb, u16 x, u16 y) {
    u8 level = battery_level();
    for (u8 i = 0; i < 100; i++) {
        u8 rx = 12 - i / 8;
        u8 ry = 7 - i % 8;
        if (rx == 0) ry -= 2;
        for (u8 px = 0; px < BATTERY_SCALE; px++) {
            for (u8 py = 0; py < BATTERY_SCALE; py++) {
                FramebufferPixel* pixel = Framebuffer_get_pixel(
                    fb, x + rx * BATTERY_SCALE + px, y + ry * BATTERY_SCALE + py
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

static void render_undo(Framebuffer fb, u16 x, u16 y) {
    u8 current = (
        state_cache.undo.current +
        UNDO_BUFFER_SIZE -
        state_cache.undo.start
    ) % UNDO_BUFFER_SIZE;
    u8 end = (
        state_cache.undo.end +
        UNDO_BUFFER_SIZE -
        state_cache.undo.start
    ) % UNDO_BUFFER_SIZE;
    for (u8 i = 0; i < UNDO_BUFFER_SIZE - 1; i++) {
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

static void render_pixel_size(Framebuffer fb, u16 x, u16 y) {
    u8 pixel_size = get_zoom_factor() / state_cache.image_size;
    if (pixel_size > PIXEL_SIZE) pixel_size = PIXEL_SIZE;
    if (pixel_size == 0) pixel_size = 1;
    u8 gap_low = (PIXEL_SIZE - pixel_size) / 2;
    u8 gap_high = gap_low + pixel_size;
    for (u8 rx = 0; rx < PIXEL_SIZE; rx++) {
        for (u8 ry = 0; ry < PIXEL_SIZE; ry++) {
            FramebufferPixel* pixel = Framebuffer_get_pixel(
                fb, x + rx, y + ry
            );
            u8 c = 0x80;
            if (
                rx >= gap_low && rx < gap_high &&
                ry >= gap_low && ry < gap_high
            ) c = 0xff;
            pixel->r = c;
            pixel->g = c;
            pixel->b = c;
        }
    }
}
