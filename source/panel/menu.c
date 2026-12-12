#include "menu.h"
#include <math.h>
#include "../icon.h"
#include "../state.h"

#define self state_cache.panel.menu

static void select_menu_main(Quadrant input_quadrant);
static void select_menu_misc(Quadrant input_quadrant, bool use_key);
static void select_menu_draw(Quadrant input_quadrant);
static void select_menu_color(Quadrant input_quadrant, bool use_key);

void initialize_panel_menu() {
    self.current = MENU_NONE;
}

void input_menu(
    float circle_magnitude,
    circlePosition last_circle,
    float last_circle_magnitude,
    bool use_key
) {
    if (circle_magnitude > 0.1) {
        if (self.current == MENU_NONE)
            self.current = MENU_MAIN;
    } else {
        // Check for end of menu input
        if (last_circle_magnitude > 0.1) {
            Quadrant input_quadrant = get_quadrant(
                last_circle.dx,
                -last_circle.dy,
                -1 // Slightly overlapping quadrants, no boundary gaps
            );
            bool exit_menu = self.current != MENU_MAIN;
            switch (self.current) {
                case MENU_MAIN:
                    select_menu_main(input_quadrant);
                    break;
                case MENU_MISC:
                    select_menu_misc(input_quadrant, use_key);
                    break;
                case MENU_DRAW:
                    select_menu_draw(input_quadrant);
                    break;
                case MENU_COLOR:
                    select_menu_color(input_quadrant, use_key);
                case MENU_NONE:
                    // Should be impossible
                    break;
            }
            if (exit_menu) self.current = MENU_NONE;
        }
    }
}

static void select_menu_main(Quadrant input_quadrant) {
    switch (input_quadrant) {
        case QUADRANT_UP:
            // / Layers
            self.current = MENU_MISC;
            break;
        case QUADRANT_RIGHT:
            self.current = MENU_DRAW;
            break;
        case QUADRANT_DOWN:
            self.current = MENU_COLOR;
            break;
        case QUADRANT_LEFT:
            // Select
            self.current = MENU_NONE;
            break;
        case QUADRANT_BOUNDARY:
            // Should be impossible
            break;
    }
}

static void select_menu_misc(Quadrant input_quadrant, bool use_key) {
    switch (input_quadrant) {
        case QUADRANT_UP:
            state_cache.current_tool = TOOL_ZOOM;
            break;
        case QUADRANT_RIGHT:
            redo();
            break;
        case QUADRANT_DOWN:
            if (!use_key) {
                // Save
            } else {
                state_cache.current_tool = TOOL_EXPORT;
            }
            break;
        case QUADRANT_LEFT:
            undo();
            break;
        case QUADRANT_BOUNDARY:
            // Should be impossible
            break;
    }
}

static void select_menu_draw(Quadrant input_quadrant) {
    switch (input_quadrant) {
        case QUADRANT_UP:
            state_cache.current_tool = TOOL_FILL;
            break;
        case QUADRANT_RIGHT:
            state_cache.current_tool = TOOL_DRAW;
            break;
        case QUADRANT_DOWN:
            // Eraser
            break;
        case QUADRANT_LEFT:
            state_cache.current_tool = TOOL_LINE;
            break;
        case QUADRANT_BOUNDARY:
            // Should be impossible
            break;
    }
}

static void select_menu_color(Quadrant input_quadrant, bool use_key) {
    switch (input_quadrant) {
        case QUADRANT_UP:
            if (!use_key) {
                state_cache.current_tool = TOOL_SAMPLE;
            } else {
                state_cache.current_tool = TOOL_COLOR_SLIDE;
            }
            break;
        case QUADRANT_RIGHT:
            if (!use_key) {
                if (state_cache.current_tool != 0) {
                    state_cache.current_tool = TOOL_COLOR_EDIT;
                    edit_color_start(state_cache.current_color);
                }
            } else {
                state_cache.current_tool = TOOL_COLOR_COPY;
            }
            break;
        case QUADRANT_DOWN:
            if (!use_key) {
                state_cache.current_tool = TOOL_COLOR_SELECT;
            } else {
                state_cache.current_tool = TOOL_COLOR_MOVE;
            }
            break;
        case QUADRANT_LEFT:
            if (!use_key) {
                state_cache.current_tool = TOOL_COLOR_ADD;
            } else {
                state_cache.current_tool = TOOL_COLOR_REMOVE;
            }
            break;
        case QUADRANT_BOUNDARY:
            // Should be impossible
            break;
    }
}

// Select:
//     Rectangle +/-
//     Color +/-
//     None / Invert
//     Lasso +/-

/*
    Layers:
        Select up / Move up
        Toggle hidden / Toggle locked
        Select down / Move down
        Merge down / Delete

        Scale current layer

    Top screen info:
        Current tool
*/

void render_menu(Framebuffer fb) {
    if (self.current == MENU_NONE) return;

    // Menu parameters
    u16 outer_radius = 100;
    u16 inner_radius = 40;
    u16 select_scale = 10;
    u16 half_border = 2;
    FramebufferPixel color_main = { .r = 0x80, .g = 0x80, .b = 0x80 };
    FramebufferPixel color_border = { .r = 0x40, .g = 0x40, .b = 0x40 };
    u16 center_x = fb.width / 2;
    u16 center_y = SCREEN_HEIGHT / 2;

    // Animation values
    float circle_magnitude = get_circle_magnitude(state_cache.input.last_circle);
    float select_mod = fmin(
        circle_magnitude - state_settings.circle_dead_zone,
        100
    ) / 100;
    if (circle_magnitude < 0.1) select_mod = 0;
    Quadrant circle_quadrant = get_quadrant(
        state_cache.input.last_circle.dx,
        -state_cache.input.last_circle.dy,
        -1 // Slightly overlapping quadrants, no boundary gaps
    );
    u16 select_radius = select_mod * select_scale;

    // Draw menu base
    s16 left = -outer_radius - select_scale;
    s16 right = outer_radius + select_scale;
    s16 top = -outer_radius - select_scale;
    s16 bottom = outer_radius + select_scale;
    for (s16 x = left; x <= right; x++) {
        for (s16 y = top; y <= bottom; y++) {
            FramebufferPixel* pixel = Framebuffer_get_pixel(
                fb, x + center_x, y + center_y
            );
            Quadrant pixel_quadrant = get_quadrant(x, y, half_border);
            float distance = pythagoras(x, y);
            if (pixel_quadrant == circle_quadrant)
                distance -= select_radius;
            if (distance <= outer_radius && distance > inner_radius) {
                if (pixel_quadrant != QUADRANT_BOUNDARY) {
                    *pixel = color_main;
                } else {
                    *pixel = color_border;
                }
            }
        }
    }

    // Draw icons
    u8 offset = inner_radius + (outer_radius - inner_radius) / 2;
    u8 offset_up = offset;
    u8 offset_right = offset;
    u8 offset_down = offset;
    u8 offset_left = offset;
    switch (circle_quadrant) {
        case QUADRANT_UP:
            offset_up += select_radius;
            break;
        case QUADRANT_RIGHT:
            offset_right += select_radius;
            break;
        case QUADRANT_DOWN:
            offset_down += select_radius;
            break;
        case QUADRANT_LEFT:
            offset_left += select_radius;
            break;
        case QUADRANT_BOUNDARY:
            // Should be impossible
            break;
    }
    u16 base_x = center_x - 16;
    u16 base_y = center_y - 16;
    u8 entry = 0;
    if (state_cache.input.last_use_key) entry += 4;
    u32 (*(*icons)[8])[32] = &icon_menu[self.current];
    render_icon(fb, base_x, base_y - offset_up, (*icons)[entry + 0]);
    render_icon(fb, base_x + offset_right, base_y, (*icons)[entry + 1]);
    render_icon(fb, base_x, base_y + offset_down, (*icons)[entry + 2]);
    render_icon(fb, base_x - offset_left, base_y, (*icons)[entry + 3]);
}
