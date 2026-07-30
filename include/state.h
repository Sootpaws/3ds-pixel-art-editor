#ifndef _H_STATE
#define _H_STATE

#include <3ds.h>
#include "ui.h"

typedef enum {
    TOOL_ZOOM,
    TOOL_DRAW,
    TOOL_LINE,
    TOOL_U2,
} Tool;

/// State saved as part of the current image
typedef struct {
    u8* image;
} StateSave;
extern StateSave state_save;

/// State lost when the editor is closed
typedef struct {
    // This is computed from the image's layer data
    u16 image_size;

    Tool current_tool;
    Menu current_menu;

    /// Drawing view parameters
    struct {
        float x;
        float y;
        /// Raw zoom accumulator, use get_zoom_factor for the
        /// actual scaling factor
        u32 zoom;
    } draw_view;

    /// Input tracking data
    struct {
        touchPosition last_touch;
        touchPosition drag_start;

        // This includes additions from the X/Y/A/B buttons
        circlePosition last_circle;
    } input;
} StateCache;
extern StateCache state_cache;

/// State saved as part of the user settings
typedef struct {
    float zoom_sensitivity;
    float circle_dead_zone;
} StateSettings;
extern StateSettings state_settings;

float get_zoom_factor();

#endif
