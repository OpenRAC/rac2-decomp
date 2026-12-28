#include "common.h"
#include "enums/text_id_kr.h"
#include "structs/map_overlay.h"
#include "structs/ui_kr.h"
#include "game/text.h"

extern char g_str_string_format[];
extern char g_str_status_format_kr[]; /* "%d/%d": sits where v1.01 has "%d" (g_str_count_format), but plain "%d" is elsewhere in v2.00 */
extern int g_info_panel_counter_shift_x __attribute__((sda));
extern MapOverlay g_map_overlay_state;
extern int sprintf(char *, const char *, ...);
extern void label_set_alignment(char *, int);
extern void label_draw_kr(char *);
extern int save_count_entries_above_threshold_kr(int);
extern int level_get_table_value_kr(int);
extern float *widget_get_position(char *);
extern void widget_set_position(char *, float, float, float, float);

/* Draws the info panel's counter texts for the current location, when it is one of the first twenty. */
void planet_screen_draw_counters_kr(UiPlanetScreen *object)
{
    MapOverlay *base = &g_map_overlay_state;

    if ((unsigned int)(base->level - 1) < 20) {
        sprintf(object->counter_texts, g_str_string_format, GetLocalizedString(TEXT_FOUND));
        label_set_alignment(object->counters, 0);
        label_draw_kr(object->counters);
        sprintf(object->counter_texts, g_str_status_format_kr, save_count_entries_above_threshold_kr(base->level),
                      level_get_table_value_kr(base->level));
        widget_set_position(object->counters, widget_get_position(object->counters)[0] + (float)g_info_panel_counter_shift_x,
                      widget_get_position(object->counters)[1], 0.0f, 0.0f);
        label_set_alignment(object->counters, 2);
        label_draw_kr(object->counters);
        label_draw_kr(&object->hint);
    }
}
