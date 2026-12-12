#include "../common.h"
#include "../state.h"
#include "colors.h"
#include "color_editor/mod.h"
#include "file_picker.h"
#include "image.h"
#include "status.h"

void initialize_panel() {
    initialize_panel_color_editor();
    initialize_panel_colors();
    initialize_panel_file_picker();
    initialize_panel_image();
    initialize_panel_menu();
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
