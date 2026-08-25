#include <math.h>
#include <stdio.h>
#include "colors.h"
#include "composite.h"
#include "state.h"
#include "tools.h"

bool input() {
    touchPosition current_touch;
    circlePosition current_circle;
    u32 keys = read_input(&current_circle, &current_touch);
    bool in_menu = state_cache.current_menu != MENU_NONE;

    if (keys & KEY_START) return true;
    bool last_use_tool = state_cache.input.last_use_tool;
    bool use_key = keys & (KEY_L | KEY_R);
    bool use_tool = use_key && !in_menu;
    state_cache.input.last_use_tool = use_tool;

    // Drag delta
    touchPosition last_touch = state_cache.input.last_touch;
    s16 drag_x = 0;
    s16 drag_y = 0;
    bool touch_active = current_touch.px != 0 && current_touch.py != 0;
    bool last_touch_active = last_touch.px != 0 && last_touch.py != 0;
    if (touch_active && last_touch_active) {
        drag_x = current_touch.px - last_touch.px;
        drag_y = current_touch.py - last_touch.py;
    }
    state_cache.input.last_touch = current_touch;

    // Circle pad / X/Y/A/B
    s16 button_delta = 150;
    circlePosition last_circle = state_cache.input.last_circle;
    if (keys & KEY_X) current_circle.dy += button_delta;
    if (keys & KEY_B) current_circle.dy -= button_delta;
    if (keys & KEY_Y) current_circle.dx -= button_delta;
    if (keys & KEY_A) current_circle.dx += button_delta;
    float circle_magnitude = get_circle_magnitude(current_circle);
    if (fabs(circle_magnitude) < 0.1) {
        // Inside dead zone
        current_circle.dx = 0;
        current_circle.dy = 0;
    }
    float last_circle_magnitude = get_circle_magnitude(last_circle);
    state_cache.input.last_circle = current_circle;

    input_menu(circle_magnitude, last_circle, last_circle_magnitude, use_key);
    input_tools(
        use_tool, last_use_tool,
        current_touch, last_touch,
        touch_active, last_touch_active,
        drag_x, drag_y
    );

    return false;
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

void render_info(Framebuffer fb) {
    for (u16 x = SCREEN_TOP_WIDTH - 32; x < SCREEN_TOP_WIDTH; x++) {
        for (u16 y = 0; y < SCREEN_HEIGHT; y++) {
            FramebufferPixel* pixel = Framebuffer_get_pixel(fb, x, y);
            pixel->r = 0xa0;
            pixel->g = 0xa0;
            pixel->b = 0xa0;
        }
    }
    render_battery(fb, SCREEN_TOP_WIDTH - 32 + 3, 4);
    render_undo(fb, SCREEN_TOP_WIDTH - 32 + 4, 4 + 8 * 2 + 4);
}

void render() {
    // Get framebuffers for this frame
    Framebuffer upper_fb;
    upper_fb.buffer = (FramebufferPixel*)get_framebuffer_top();
    upper_fb.width = SCREEN_TOP_WIDTH;
    upper_fb.pitch = SCREEN_TOP_WIDTH;
    upper_fb.offset = 0;
    Framebuffer lower_fb;
    lower_fb.buffer = (FramebufferPixel*)get_framebuffer_bottom();
    lower_fb.width = SCREEN_BOTTOM_WIDTH;
    lower_fb.pitch = SCREEN_BOTTOM_WIDTH;
    lower_fb.offset = 0;
    // Limited framebuffers for top screen sections
    Framebuffer upper_fb_image = upper_fb;
    upper_fb_image.width = SCREEN_HEIGHT;
    upper_fb_image.offset = 32 * 4;

    // Clear screen
    for (u16 x = 0; x < upper_fb.width; x++) {
        for (u16 y = 0; y < SCREEN_HEIGHT; y++) {
            FramebufferPixel* pixel = Framebuffer_get_pixel(upper_fb, x, y);
            pixel->r = 0;
            pixel->g = 0;
            pixel->b = 0;
        }
    }
    for (u16 x = 0; x < lower_fb.width; x++) {
        for (u16 y = 0; y < SCREEN_HEIGHT; y++) {
            FramebufferPixel* pixel = Framebuffer_get_pixel(lower_fb, x, y);
            pixel->r = 0;
            pixel->g = 0;
            pixel->b = 0;
        }
    }

    render_info(upper_fb);
    switch (state_cache.current_tool) {
        case TOOL_ZOOM:
        case TOOL_DRAW:
        case TOOL_LINE:
        case TOOL_SAMPLE:
            render_colors(upper_fb);
            render_image(lower_fb);
            break;
        case TOOL_COLOR_MOVE:
        case TOOL_COLOR_SELECT:
        case TOOL_COLOR_ADD:
        case TOOL_COLOR_REMOVE:
            render_image(upper_fb_image);
            render_colors(lower_fb);
            break;
        case TOOL_COLOR_EDIT:
            break;
    }
    render_menu(lower_fb);

    switch (state_cache.current_tool) {
        case TOOL_ZOOM:
	        printf("\x1b[2;0HTool: Zoom        ");
	        break;
	    case TOOL_DRAW:
	        printf("\x1b[2;0HTool: Draw        ");
	        break;
	    case TOOL_LINE:
	        printf("\x1b[2;0HTool: Line        ");
	        break;
	    case TOOL_SAMPLE:
	        printf("\x1b[2;0HTool: Sample      ");
	        break;
	    case TOOL_COLOR_EDIT:
	        printf("\x1b[2;0HTool: Edit Color  ");
	        break;
	    case TOOL_COLOR_MOVE:
	        printf("\x1b[2;0HTool: Move Color  ");
	        break;
   	    case TOOL_COLOR_SELECT:
   	        printf("\x1b[2;0HTool: Select Color");
   	        break;
   	    case TOOL_COLOR_ADD:
   	        printf("\x1b[2;0HTool: Add Color   ");
   	        break;
 	    case TOOL_COLOR_REMOVE:
 	        printf("\x1b[2;0HTool: Remove Color");
 	        break;
	}
}

int main(int argc, char** argv) {
    platform_setup();
	printf("\x1b[2J");
	initialize();

	// Main loop
	while (check_loop()) {
        if (input()) break;
        render();
		end_frame();
	}

	return 0;
}
