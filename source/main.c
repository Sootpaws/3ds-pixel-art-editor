#include <math.h>
#include "panel/colors.h"
#include "panel/color_editor/mod.h"
#include "panel/file_picker.h"
#include "panel/image.h"
#include "panel/status.h"
#include "state.h"
#include "tools.h"

bool input() {
    touchPosition current_touch;
    circlePosition current_circle;
    u32 keys = read_input(&current_circle, &current_touch);
    bool in_menu = state_cache.panel.menu.current != MENU_NONE;

    if (keys & KEY_START) return true;
    bool last_use_tool = state_cache.input.last_use_tool;
    bool use_key = keys & (KEY_L | KEY_R);
    state_cache.input.last_use_key = use_key;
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

    state_cache.last_tool = state_cache.current_tool;

    input_menu(circle_magnitude, last_circle, last_circle_magnitude, use_key);
    input_tools(
        use_tool, last_use_tool,
        current_touch, last_touch,
        touch_active, last_touch_active,
        drag_x, drag_y
    );

    return false;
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
    Framebuffer upper_fb_left = upper_fb;
    upper_fb_left.width = (SCREEN_TOP_WIDTH - 32) / 2;
    Framebuffer upper_fb_right = upper_fb;
    upper_fb_right.width = (SCREEN_TOP_WIDTH - 32) / 2;
    upper_fb_right.offset = (SCREEN_TOP_WIDTH - 32) / 2;
    Framebuffer upper_fb_side = upper_fb;
    upper_fb_side.width = 128;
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
    switch (get_layout(state_cache.current_tool)) {
        case LAYOUT_IMAGE:
            render_colors(upper_fb_left);
            render_image(lower_fb);
            break;
        case LAYOUT_EXPORT:
            render_colors(upper_fb_side);
            render_image(upper_fb_image);
            render_file_picker(lower_fb);
            break;
        case LAYOUT_COLOR:
            render_image(upper_fb_image);
            render_colors(lower_fb);
            break;
        case LAYOUT_COLOR_EDIT:
            render_colors(upper_fb_side);
            render_image(upper_fb_image);
            render_color_editor(lower_fb);
            break;
    }
    render_menu(lower_fb);
}

int main(int argc, char** argv) {
    platform_setup();
	initialize();

	// Main loop
	while (check_loop()) {
        if (input()) break;
        render();
		end_frame();
	}

	return 0;
}
