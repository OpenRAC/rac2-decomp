#include "common.h"
#include "structs/ui_us2.h"
#include "game/text.h"


extern char g_str_string_format[];
extern char g_str_status_format[]; /* "%d/%d": sits where v1.01 has "%d" (g_str_count_format), but plain "%d" is elsewhere in v2.00 */
extern int g_info_panel_counter_shift_x __attribute__((sda));
extern char g_map_overlay_state[];
extern int sprintf(char *, const char *, ...);
extern void label_set_alignment(char *, int);
extern void label_draw_us2(char *);
extern int save_count_entries_above_threshold_us2(int);
extern int level_get_table_value_us2(int);
extern float *widget_get_position(char *);
extern void widget_set_position(char *, float, float, float, float);

/* planet_screen_draw_counters_us2, reduced from planet_screen_draw_counters's first row: while the entry at +0x230 is 1 to 20, formats message
 * 0x2C51 and two values derived from it into the buffer at +0x6C0, places the text object at +0x470 and draws it,
 * then draws the object at +0x578. */
/* Draws the info panel's counter texts for the current location, when it is one of the first twenty. (USA v2.00) */
void planet_screen_draw_counters_us2(UiPlanetScreen *self)
{
    float zero = 0.0f;
    char *base = g_map_overlay_state;

    if ((unsigned int)(*(int *)(base + 0x230) - 1) < 20) {
        sprintf(self->counter_texts, g_str_string_format, GetLocalizedString(0x2C51));
        label_set_alignment(self->counters, 0);
        label_draw_us2(self->counters);
        sprintf(self->counter_texts, g_str_status_format, save_count_entries_above_threshold_us2(*(int *)(base + 0x230)),
                      level_get_table_value_us2(*(int *)(base + 0x230)));
        widget_set_position(self->counters, widget_get_position(self->counters)[0] + (float)g_info_panel_counter_shift_x,
                      widget_get_position(self->counters)[1], zero, zero);
        label_set_alignment(self->counters, 2);
        label_draw_us2(self->counters);
        label_draw_us2(&self->hint);
    }
}
