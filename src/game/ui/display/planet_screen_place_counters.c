#include "common.h"
#include "enums/text_id.h"
#include "structs/vector.h"
#include "structs/ui.h"
#include "game/save.h"
#include "game/render.h"
#include "game/text.h"

extern void widget_set_position(char *p, float x, float y, float zero, float zero2);

extern float g_info_panel_counter_x0 __attribute__((sda));

extern float g_info_panel_counter_x1 __attribute__((sda));

extern float g_info_panel_counter_x2 __attribute__((sda));

extern float g_info_panel_counter_offset_x __attribute__((sda));

extern float g_info_panel_counter_y0;

extern float g_info_panel_counter_y1;

extern float g_info_panel_counter_y2;

extern float g_info_panel_counter_offset_y;

/* Moves four of the panel parts to their places next to the panel position. */
void planet_screen_place_counters(UiPlanetScreen *object)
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

extern char g_str_string_format[];
extern char g_str_count_format[];
extern int g_info_panel_rect_left __attribute__((sda));
extern int g_info_panel_rect_top;
extern int g_info_panel_rect_right __attribute__((sda));
extern int g_info_panel_rect_bottom;
extern int g_info_panel_counter_shift_x __attribute__((sda));
extern int sprintf(char *, const char *, ...);
extern void label_set_alignment(char *, int);
extern float *widget_get_position(char *);

/* formats three message strings (0x2DBB to 0x2DBD) and a count each into buffers at +0x600/+0x618/+0x630,
   places the text objects at +0x410/+0x458/+0x4A0 from the position pointer at +0x2A8, then draws one box;
   AppendScreenRectPacket takes its colour as unsigned long (as in draw_menu_check_box.c): with an int the argument setup
   is scheduled differently from retail */
/* Draws the three counter lines of the panel and the box behind them. */
void planet_screen_draw_counters(UiPlanetScreen *object)
{
    float zero = 0.0f;

    sprintf(object->counter_texts, g_str_string_format, GetLocalizedString(TEXT_FOUND));
    label_set_alignment(object->counters, 0);
    label_draw(object->counters);
    sprintf(object->counter_texts, g_str_count_format, count_platinum_bolts());
    widget_set_position(object->counters, widget_get_position(object->counters)[0] + (float)g_info_panel_counter_shift_x,
                  widget_get_position(object->counters)[1], zero, zero);
    label_set_alignment(object->counters, 2);
    label_draw(object->counters);

    sprintf(object->counter_texts[1], g_str_string_format, GetLocalizedString(TEXT_USED));
    label_set_alignment(&object->counters[1], 0);
    label_draw(&object->counters[1]);
    sprintf(object->counter_texts[1], g_str_count_format, count_spent_platinum_bolts());
    widget_set_position(&object->counters[1], widget_get_position(&object->counters[1])[0] + (float)g_info_panel_counter_shift_x,
                  widget_get_position(&object->counters[1])[1], zero, zero);
    label_set_alignment(&object->counters[1], 2);
    label_draw(&object->counters[1]);

    sprintf(object->counter_texts[2], g_str_string_format, GetLocalizedString(TEXT_REMAIN));
    label_set_alignment(&object->counters[2], 0);
    label_draw(&object->counters[2]);
    sprintf(object->counter_texts[2], g_str_count_format, count_free_platinum_bolts());
    widget_set_position(&object->counters[2], widget_get_position(&object->counters[2])[0] + (float)g_info_panel_counter_shift_x,
                  widget_get_position(&object->counters[2])[1], zero, zero);
    label_set_alignment(&object->counters[2], 2);
    label_draw(&object->counters[2]);

    label_draw(&object->hint);
    {
        Vec2f *box = (Vec2f *)object->position;

        AppendScreenRectPacket((int)box->x + g_info_panel_rect_left, (int)box->y + g_info_panel_rect_top, (int)box->x + g_info_panel_rect_right,
                      (int)box->y + g_info_panel_rect_bottom, 0x55F0C070UL, 0);
    }
}
