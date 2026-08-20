#ifndef _H_TOOLS
#define _H_TOOLS

#include "platform.h"

void input_tools(
    bool use_tool, bool last_use_tool,
    touchPosition current_touch, touchPosition last_touch,
    bool touch_active, bool last_touch_active,
    s16 drag_x, s16 drag_y
);

void draw_line(s16 start_x, s16 start_y, s16 end_x, s16 end_y);

#endif
