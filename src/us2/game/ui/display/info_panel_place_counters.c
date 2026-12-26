#include "common.h"
#include "structs/ui_us2.h"

extern void widget_set_position(char *p, float x, float y, float zero, float zero2);
extern float g_info_panel_counter_x0 __attribute__((sda));
extern float g_info_panel_counter_x1 __attribute__((sda));
extern float g_info_panel_counter_x2 __attribute__((sda));
extern float g_info_panel_counter_offset_x __attribute__((sda));
extern float g_info_panel_counter_y0;
extern float g_info_panel_counter_y1;
extern float g_info_panel_counter_y2;
extern float g_info_panel_counter_offset_y;
typedef struct pos {
    float x;
    float y;
} pos;

/* Places the three counter texts and the counter shift text relative to the panel anchor. */
void planet_screen_place_counters_us2(UiPlanetScreen *self)
{
    float zero = 0.0f;

    widget_set_position(&self->hint, g_info_panel_counter_offset_x + ((pos *)self->position)->x,
            g_info_panel_counter_offset_y + ((pos *)self->position)->y, zero, zero);
    widget_set_position(self->counters, g_info_panel_counter_x0 + ((pos *)self->position)->x,
            g_info_panel_counter_y0 + ((pos *)self->position)->y, zero, zero);
    widget_set_position(&self->counters[1], g_info_panel_counter_x1 + ((pos *)self->position)->x,
            g_info_panel_counter_y1 + ((pos *)self->position)->y, zero, zero);
    widget_set_position(&self->counters[2], g_info_panel_counter_x2 + ((pos *)self->position)->x,
            g_info_panel_counter_y2 + ((pos *)self->position)->y, zero, zero);
}
