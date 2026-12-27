#include "common.h"
#include "structs/vector.h"
#include "structs/ui_us2.h"
#include "game/ui.h"

extern float g_info_panel_counter_x0 __attribute__((sda));
extern float g_info_panel_counter_x1 __attribute__((sda));
extern float g_info_panel_counter_x2 __attribute__((sda));
extern float g_info_panel_counter_offset_x __attribute__((sda));
extern float g_info_panel_counter_y0;
extern float g_info_panel_counter_y1;
extern float g_info_panel_counter_y2;
extern float g_info_panel_counter_offset_y;

/* Places the three counter texts and the counter shift text relative to the panel anchor. */
void planet_screen_place_counters_us2(UiPlanetScreen *object)
{

    widget_set_position(&object->hint, g_info_panel_counter_offset_x + ((Vec2f *)object->position)->x,
            g_info_panel_counter_offset_y + ((Vec2f *)object->position)->y, 0.0f, 0.0f);
    widget_set_position(object->counters, g_info_panel_counter_x0 + ((Vec2f *)object->position)->x,
            g_info_panel_counter_y0 + ((Vec2f *)object->position)->y, 0.0f, 0.0f);
    widget_set_position(&object->counters[1], g_info_panel_counter_x1 + ((Vec2f *)object->position)->x,
            g_info_panel_counter_y1 + ((Vec2f *)object->position)->y, 0.0f, 0.0f);
    widget_set_position(&object->counters[2], g_info_panel_counter_x2 + ((Vec2f *)object->position)->x,
            g_info_panel_counter_y2 + ((Vec2f *)object->position)->y, 0.0f, 0.0f);
}
