#include "tools.h"
#include <stdlib.h>
#include "panel/color_editor/mod.h"
#include "panel/colors.h"
#include "panel/file_picker.h"
#include "disk.h"
#include "state.h"

void draw_line(s16 start_x, s16 start_y, s16 end_x, s16 end_y);
void flood_fill(s16 x, s16 y, u8 replace);
u16 color_position(u16 px, u16 py);

void input_tools(
    bool use_tool, bool last_use_tool,
    touchPosition current_touch, touchPosition last_touch,
    bool touch_active, bool last_touch_active,
    s16 drag_x, s16 drag_y
) {
    bool tool_active = touch_active && use_tool;
    last_touch_active &= last_use_tool;
    if (tool_active && !last_touch_active) {
        state_cache.input.drag_start = current_touch;
    }

    s16 start_x;
    s16 start_y;
    s16 end_x;
    s16 end_y;
    switch (state_cache.current_tool) {
        case TOOL_ZOOM:
            if (use_tool) state_cache.panel.image.zoom -= drag_y;
            break;
        case TOOL_EXPORT:
            char* path = input_file_picker(
                current_touch, tool_active, last_touch_active
            );
            if (path != NULL) {
                export(path);
                file_picker_up();
            }
            break;
        case TOOL_FILL:
            if (tool_active) {
                s16 x = screen_to_image_x(current_touch.px);
                s16 y = screen_to_image_y(current_touch.py);
                if (in_bounds(x, y, state_cache.image_size, state_cache.image_size)) {
                    u8 replace = state_save.image[x + y * state_cache.image_size];
                    if (replace != state_cache.current_color) {
                        start_action(state_cache.current_color);
                        flood_fill(x, y, replace);
                        end_action();
                    }
                }
            }
            break;
        case TOOL_DRAW:
            start_x = screen_to_image_x(last_touch.px);
            start_y = screen_to_image_y(last_touch.py);
            end_x = screen_to_image_x(current_touch.px);
            end_y = screen_to_image_y(current_touch.py);
            if (tool_active && last_touch_active) {
                draw_line(start_x, start_y, end_x, end_y);
            } else if (tool_active && !last_touch_active) {
                start_action(state_cache.current_color);
                draw_line(end_x, end_y, end_x, end_y);
            } else if (!tool_active && last_touch_active) {
                end_action();
            }
            break;
        case TOOL_ERASE:
            start_x = screen_to_image_x(last_touch.px);
            start_y = screen_to_image_y(last_touch.py);
            end_x = screen_to_image_x(current_touch.px);
            end_y = screen_to_image_y(current_touch.py);
            if (tool_active && last_touch_active) {
                draw_line(start_x, start_y, end_x, end_y);
            } else if (tool_active && !last_touch_active) {
                // Color 0 is always present and fully transparent
                start_action(0);
                draw_line(end_x, end_y, end_x, end_y);
            } else if (!tool_active && last_touch_active) {
                end_action();
            }
            break;
        case TOOL_LINE:
            if (!tool_active && last_touch_active) {
                s16 start_x = screen_to_image_x(state_cache.input.drag_start.px);
                s16 start_y = screen_to_image_y(state_cache.input.drag_start.py);
                s16 end_x = screen_to_image_x(last_touch.px);
                s16 end_y = screen_to_image_y(last_touch.py);
                start_action(state_cache.current_color);
                draw_line(start_x, start_y, end_x, end_y);
                end_action();
            }
            break;
        case TOOL_SAMPLE:
            if (tool_active) {
                s16 x = screen_to_image_x(current_touch.px);
                s16 y = screen_to_image_y(current_touch.py);
                if (in_bounds(x, y, state_cache.image_size, state_cache.image_size)) {
                    state_cache.current_color = state_save.image[x + y * state_cache.image_size];
                }
            }
            break;
        case TOOL_COLOR_SLIDE:
            if (!tool_active && last_touch_active) {
                s16 start_index = color_position(
                    state_cache.input.drag_start.px,
                    state_cache.input.drag_start.py
                );
                s16 end_index = color_position(last_touch.px, last_touch.py);
                move_color(start_index, end_index, true);
            }
            break;
        case TOOL_COLOR_EDIT:
            if (tool_active) {
                if (current_touch.px < SCREEN_BOTTOM_WIDTH / 2) {
                    state_cache.panel.color_editor.editor = EDITOR_HSV;
                } else {
                    state_cache.panel.color_editor.editor = EDITOR_HEX;
                }
            }
            break;
        case TOOL_COLOR_COPY:
            if (tool_active && !last_touch_active) {
                u16 index = color_at_display(
                    color_position(current_touch.px, current_touch.py)
                );
                if (index != 0) {
                    Color new_color = state_save.colors.table[
                        state_cache.current_color
                    ].as.present.color;
                    Color* modified_color = &state_save.colors.table[index].as.present.color;
                    if (
                        modified_color->r != new_color.r ||
                        modified_color->g != new_color.g ||
                        modified_color->b != new_color.b
                    ) {
                        edit_color_start(index);
                        *modified_color = new_color;
                        edit_color_end();
                    }
                }
            }
            break;
        case TOOL_COLOR_SELECT:
            if (tool_active && !last_touch_active) {
                u16 index = color_at_display(
                    color_position(current_touch.px, current_touch.py)
                );
                if (index == 0 || state_save.colors.table[index].display_index != 0) {
                    state_cache.current_color = index;
                }
            }
            break;
        case TOOL_COLOR_MOVE:
            if (!tool_active && last_touch_active) {
                s16 start_index = color_position(
                    state_cache.input.drag_start.px,
                    state_cache.input.drag_start.py
                );
                s16 end_index = color_position(last_touch.px, last_touch.py);
                move_color(start_index, end_index, false);
            }
            break;
        case TOOL_COLOR_ADD:
            if (tool_active && !last_touch_active) {
                add_color(color_position(current_touch.px, current_touch.py));
            }
            break;
        case TOOL_COLOR_REMOVE:
            if (tool_active && !last_touch_active) {
                remove_color(color_position(current_touch.px, current_touch.py));
            }
            break;
    }

    if (!use_tool) {
        switch (get_layout(state_cache.current_tool)) {
            case LAYOUT_IMAGE:
                float base_move = state_cache.image_size / get_zoom_factor();
                state_cache.panel.image.x += drag_x * base_move;
                state_cache.panel.image.y += drag_y * base_move;
                break;
            case LAYOUT_EXPORT:
                if (drag_y > 0 && state_cache.panel.file_picker.scroll < drag_y) {
                    state_cache.panel.file_picker.scroll = 0;
                } else {
                    state_cache.panel.file_picker.scroll -= drag_y;
                }
                u16 max_scroll = state_cache.panel.file_picker.count * 16;
                if (state_cache.panel.file_picker.scroll > max_scroll)
                    state_cache.panel.file_picker.scroll = max_scroll;
                break;
            case LAYOUT_COLOR:
                if (drag_y > 0 && state_cache.panel.colors.scroll < drag_y) {
                    state_cache.panel.colors.scroll = 0;
                } else {
                    state_cache.panel.colors.scroll -= drag_y;
                }
                // TODO: cache this maybe?
                if (drag_y != 0) {
                    u16 max_display = 0;
                    for (u16 i = 0; i < state_save.colors.size; i++) {
                        u16 display = state_save.colors.table[i].display_index;
                        if (display > max_display) max_display = display;
                    }
                    u16 max_scroll = max_display /
                        (SCREEN_BOTTOM_WIDTH / COLOR_SIZE) * COLOR_SIZE;
                    if (state_cache.panel.colors.scroll > max_scroll)
                        state_cache.panel.colors.scroll = max_scroll;
                }
                break;
            case LAYOUT_COLOR_EDIT:
                if (touch_active) {
                    Color* current_color = &state_save.colors.table[
                        state_cache.current_color
                    ].as.present.color;
                    *current_color = input_color_editor(
                        *current_color, current_touch
                    );
                }
                break;
        }
    }

    if (
        state_cache.last_tool == TOOL_COLOR_EDIT &&
        state_cache.current_tool != TOOL_COLOR_EDIT
    ) {
        edit_color_end();
    }
}

void draw_line(s16 start_x, s16 start_y, s16 end_x, s16 end_y) {
    // Based on the algorithm from
    // https://zingl.github.io/Bresenham.pdf p13
    s8 x_advance = start_x < end_x ? 1 : -1;
    s8 y_advance = start_y < end_y ? 1 : -1;
    s16 dx = abs(end_x - start_x);
    s16 dy = -abs(end_y - start_y);
    s16 error = dx + dy;
    s16 x = start_x;
    s16 y = start_y;
    bool extra_x = false;
    while (true) {
        if (in_bounds(x, y, state_cache.image_size, state_cache.image_size))
            set_pixel(x, y);
        if (error * 2 >= dy || extra_x) {
            if (x == end_x) break;
            error = error + dy;
            x += x_advance;
        }
        if (error * 2 <= dx) {
            if (y == end_y) {
                if (x - x_advance == end_x) break;
                y -= y_advance;
                extra_x = true;
            }
            error = error + dx;
            y += y_advance;
        }
    }
}

void flood_fill(s16 x, s16 y, u8 replace) {
    if (
        in_bounds(x, y, state_cache.image_size, state_cache.image_size) &&
        state_save.image[x + y * state_cache.image_size] == replace
    ) {
        set_pixel(x, y);
        flood_fill(x + 1, y, replace);
        flood_fill(x - 1, y, replace);
        flood_fill(x, y + 1, replace);
        flood_fill(x, y - 1, replace);
    }
}

u16 color_position(u16 px, u16 py) {
    return px / COLOR_SIZE +
        (py + state_cache.panel.colors.scroll) / COLOR_SIZE * COLORS_PER_ROW;
}
