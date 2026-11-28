#ifndef _H_STATE
#define _H_STATE

#include <stddef.h>
#include "panel/color_editor/mod.h"
#include "panel/menu.h"

#define UNDO_BUFFER_SIZE 64

typedef enum {
    TOOL_ZOOM,
    TOOL_EXPORT,
    TOOL_FILL,
    TOOL_DRAW,
    TOOL_LINE,
    TOOL_SAMPLE,
    TOOL_COLOR_SLIDE,
    TOOL_COLOR_EDIT,
    TOOL_COLOR_COPY,
    TOOL_COLOR_SELECT,
    TOOL_COLOR_MOVE,
    TOOL_COLOR_ADD,
    TOOL_COLOR_REMOVE,
} Tool;

typedef enum {
    LAYOUT_IMAGE,
    LAYOUT_EXPORT,
    LAYOUT_COLOR,
    LAYOUT_COLOR_EDIT,
} UI_Layout;

UI_Layout get_layout(Tool current_tool);

typedef struct PixelChange_ PixelChange;

struct PixelChange_ {
    u16 x;
    u16 y;
    u16 previous_color;
    PixelChange* next_change;
};

typedef enum {
    ACTION_PIXELS,
    ACTION_COLOR_ALLOC,
    ACTION_COLOR_MOVE,
    ACTION_COLOR_EDIT,
} ActionType;

typedef struct {
    ActionType action;
    union {
        struct {
            u16 color;
            PixelChange* changed;
        } pixels;
        struct {
            bool is_free;
            Color color;
            u16 index;
        } color_alloc;
        struct {
            u16 start_index;
            u16 end_index;
            bool slide;
        } color_move;
        struct {
            u16 index;
            Color old_color;
            Color new_color;
        } color_edit;
    } as;
} UndoEntry;

typedef struct {
    u16 display_index;
    union {
        struct {
            Color color;
        } present;
        struct {
            u16 next_free;
        } absent;
    } as;
} ColorEntry;

/// State saved as part of the current image
typedef struct {
    u8* image;
    struct {
        ColorEntry* table;
        u16 size;
        u16 first_free;
    } colors;
} StateSave;
extern StateSave state_save;

/// State lost when the editor is closed
typedef struct {
    // This is computed from the image's layer data
    u16 image_size;

    u16 current_color;
    Tool current_tool;
    Tool last_tool;

    /// Undo history
    struct {
        UndoEntry buffer[UNDO_BUFFER_SIZE];
        u8 start;
        u8 end;
        u8 current;
    } undo;

    /// Panel-specific state
    struct {
        /// Color editor panel
        struct {
            ColorEditor editor;
        } color_editor;

        /// Colors panel
        struct {
            u16 scroll;
        } colors;

        /// File picker panel
        struct {
            char* current_path;
            char** entries;
            size_t count;
            u16 scroll;
        } file_picker;

        /// Image panel
        struct {
            float x;
            float y;
            /// Raw zoom accumulator, use get_zoom_factor for the
            /// actual scaling factor
            u32 zoom;
        } image;

        /// Menu panel
        struct {
            Menu current;
        } menu;
    } panel;

    /// Input tracking data
    struct {
        bool last_use_key;
        bool last_use_tool;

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

void initialize();

float get_zoom_factor();

void undo();
void redo();

void start_action();
void end_action();

void set_pixel(u16 x, u16 y);
void add_color(u16 display_index);
void remove_color(u16 display_index);
void move_color(u16 start_index, u16 end_index, bool slide);
void edit_color_start(u16 index);
void edit_color_end();
u16 color_at_display(u16 display_index);

#endif
