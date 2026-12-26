#include "common.h"
#include "structs/ui.h"

extern void func_00335E38_1(char *p, float x, float y, float zero, float zero2);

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

/* Moves four of the panel parts to their places next to the panel position. */
void planet_screen_place_counters(UiPlanetScreen *object)
{
    float zero = 0.0f;

    func_00335E38_1(&object->hint, g_info_panel_counter_offset_x + ((pos *)object->position)->x,
            g_info_panel_counter_offset_y + ((pos *)object->position)->y, zero, zero);
    func_00335E38_1(object->counters, g_info_panel_counter_x0 + ((pos *)object->position)->x,
            g_info_panel_counter_y0 + ((pos *)object->position)->y, zero, zero);
    func_00335E38_1(&object->counters[1], g_info_panel_counter_x1 + ((pos *)object->position)->x,
            g_info_panel_counter_y1 + ((pos *)object->position)->y, zero, zero);
    func_00335E38_1(&object->counters[2], g_info_panel_counter_x2 + ((pos *)object->position)->x,
            g_info_panel_counter_y2 + ((pos *)object->position)->y, zero, zero);
}

extern char g_str_string_format[];
extern char g_str_count_format[];
extern int g_info_panel_rect_left __attribute__((sda));
extern int g_info_panel_rect_top;
extern int g_info_panel_rect_right __attribute__((sda));
extern int g_info_panel_rect_bottom;
extern int g_info_panel_counter_shift_x __attribute__((sda));
extern char *GetLocalizedString(int);
extern int sprintf(char *, const char *, ...);
extern void label_set_alignment(char *, int);
extern void label_draw(char *);
extern int save_count_filled_slots(void);
extern int save_get_baseline_count(void);
extern int save_count_items_above_baseline(void);
extern float *widget_get_position(char *);
extern void widget_set_position(char *, float, float, float, float);
extern void AppendScreenRectPacket(int, int, int, int, unsigned long, int);

/* formats three message strings (0x2DBB to 0x2DBD) and a count each into buffers at +0x600/+0x618/+0x630,
   places the text objects at +0x410/+0x458/+0x4A0 from the position pointer at +0x2A8, then draws one box;
   func_0028FC48 takes its colour as unsigned long (as in 002D5E98-g8.c): with an int the argument setup
   is scheduled differently from retail */
/* Draws the three counter lines of the panel and the box behind them. */
void planet_screen_draw_counters(UiPlanetScreen *object)
{
    float zero = 0.0f;

    sprintf(object->counter_texts, g_str_string_format, GetLocalizedString(0x2DBB));
    label_set_alignment(object->counters, 0);
    label_draw(object->counters);
    sprintf(object->counter_texts, g_str_count_format, save_count_filled_slots());
    widget_set_position(object->counters, widget_get_position(object->counters)[0] + (float)g_info_panel_counter_shift_x,
                  widget_get_position(object->counters)[1], zero, zero);
    label_set_alignment(object->counters, 2);
    label_draw(object->counters);

    sprintf(object->counter_texts[1], g_str_string_format, GetLocalizedString(0x2DBC));
    label_set_alignment(&object->counters[1], 0);
    label_draw(&object->counters[1]);
    sprintf(object->counter_texts[1], g_str_count_format, save_get_baseline_count());
    widget_set_position(&object->counters[1], widget_get_position(&object->counters[1])[0] + (float)g_info_panel_counter_shift_x,
                  widget_get_position(&object->counters[1])[1], zero, zero);
    label_set_alignment(&object->counters[1], 2);
    label_draw(&object->counters[1]);

    sprintf(object->counter_texts[2], g_str_string_format, GetLocalizedString(0x2DBD));
    label_set_alignment(&object->counters[2], 0);
    label_draw(&object->counters[2]);
    sprintf(object->counter_texts[2], g_str_count_format, save_count_items_above_baseline());
    widget_set_position(&object->counters[2], widget_get_position(&object->counters[2])[0] + (float)g_info_panel_counter_shift_x,
                  widget_get_position(&object->counters[2])[1], zero, zero);
    label_set_alignment(&object->counters[2], 2);
    label_draw(&object->counters[2]);

    label_draw(&object->hint);
    {
        pos *box = (pos *)object->position;

        AppendScreenRectPacket((int)box->x + g_info_panel_rect_left, (int)box->y + g_info_panel_rect_top, (int)box->x + g_info_panel_rect_right,
                      (int)box->y + g_info_panel_rect_bottom, 0x55F0C070UL, 0);
    }
}
