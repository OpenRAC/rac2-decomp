#include "common.h"
#include "structs/ui_pal.h"

/* func_PAL_003469E8, the PAL copy of func_00344938: the same C with the PAL field offsets and string ids, where
 * the language byte D_PAL_001A7C3C picks string 0xAD3 for language 2, func_00336A78 is PAL's own func_PAL_00338770,
 * and cases 1 to 3 lose the 16.0f and pass an int local holding 0 instead of 0.0f. */

extern char *GetLocalizedString(int);
extern void label_set_text(void *, char *);
extern int sprintf(char *, const char *, ...);
extern void label_set_alignment(void *, int);
extern void label_draw_pal(void *);
extern int save_count_filled_slots(void);
extern int save_get_baseline_count(void);
extern int save_count_items_above_baseline(void);
extern float *widget_get_position(void *);
extern void widget_set_position(void *, float, float, float, float);
extern void widget_set_visible(void *, int);
extern void AppendScreenRectPacket(int, int, int, int, unsigned long, int);
extern char g_str_string_format[], g_str_count_format[], g_str_grid_label_format[];
extern unsigned char g_pal_region_mode;
extern short g_orb_counter;
extern int g_mode_setting_value;
extern int g_bolt_count;
extern int g_grid_label_x_shift __attribute__((sda));
extern int g_grid_label_rect_left __attribute__((sda));
extern int g_grid_label_rect_top;
extern int g_grid_label_rect_right __attribute__((sda));
extern int g_grid_label_rect_bottom;

void item_screen_update_labels_pal(UiItemScreen *self)
{
    int sel = 0;
    float zero;
    int off;

    if (self->group == 3)
        sel = self->column + self->row * 2;
    self->counter_texts[1][0] = 0;
    self->counter_texts[2][0] = 0;
    if (g_pal_region_mode == 2)
        label_set_text(&self->status, GetLocalizedString(0xAD3));
    else
        label_set_text(&self->status, GetLocalizedString(0xAD2));
    off = 0;
    switch (sel) {
    case 0:
        label_set_text(&self->name_label, GetLocalizedString(0xAD2));
        zero = 0.0f;
        sprintf(self->counter_texts, g_str_string_format, GetLocalizedString(0xBCC));
        label_set_alignment(self->counters, 0);
        label_draw_pal(self->counters);
        sprintf(self->counter_texts, g_str_count_format, save_count_filled_slots());
        widget_set_position(self->counters, widget_get_position(self->counters)[0] + (float)g_grid_label_x_shift,
                      widget_get_position(self->counters)[1], zero, zero);
        label_set_alignment(self->counters, 2);
        label_draw_pal(self->counters);
        sprintf(self->counter_texts[1], g_str_string_format, GetLocalizedString(0xBCD));
        label_set_alignment(&self->counters[1], 0);
        label_draw_pal(&self->counters[1]);
        sprintf(self->counter_texts[1], g_str_count_format, save_get_baseline_count());
        widget_set_position(&self->counters[1], widget_get_position(&self->counters[1])[0] + (float)g_grid_label_x_shift,
                      widget_get_position(&self->counters[1])[1], zero, zero);
        label_set_alignment(&self->counters[1], 2);
        label_draw_pal(&self->counters[1]);
        sprintf(self->counter_texts[2], g_str_string_format, GetLocalizedString(0xBCE));
        label_set_alignment(&self->counters[2], 0);
        label_draw_pal(&self->counters[2]);
        sprintf(self->counter_texts[2], g_str_count_format, save_count_items_above_baseline());
        widget_set_position(&self->counters[2], widget_get_position(&self->counters[2])[0] + (float)g_grid_label_x_shift,
                      widget_get_position(&self->counters[2])[1], zero, zero);
        label_set_alignment(&self->counters[2], 2);
        label_draw_pal(&self->counters[2]);
        break;
    case 1:
        sprintf(self->counter_texts, g_str_string_format, GetLocalizedString(0xBCC));
        label_set_alignment(self->counters, 0);
        label_draw_pal(self->counters);
        sprintf(self->counter_texts, g_str_count_format, g_orb_counter);
        widget_set_position(self->counters, widget_get_position(self->counters)[0] + (float)g_grid_label_x_shift,
                      widget_get_position(self->counters)[1], off, off);
        label_set_alignment(self->counters, 2);
        label_draw_pal(self->counters);
        label_set_text(&self->status, GetLocalizedString(0xAD1));
        label_set_text(&self->name_label, GetLocalizedString(0xAD1));
        break;
    case 2:
        sprintf(self->counter_texts, g_str_string_format, GetLocalizedString(0xBCC));
        label_set_alignment(self->counters, 0);
        label_draw_pal(self->counters);
        sprintf(self->counter_texts, g_str_count_format, g_mode_setting_value);
        widget_set_position(self->counters, widget_get_position(self->counters)[0] + (float)g_grid_label_x_shift,
                      widget_get_position(self->counters)[1], off, off);
        label_set_alignment(self->counters, 2);
        label_draw_pal(self->counters);
        label_set_text(&self->status, GetLocalizedString(0xAD0));
        label_set_text(&self->name_label, GetLocalizedString(0xAD0));
        break;
    case 3:
        sprintf(self->counter_texts, g_str_string_format, GetLocalizedString(0xBCC));
        label_set_alignment(self->counters, 0);
        label_draw_pal(self->counters);
        sprintf(self->counter_texts, g_str_count_format, g_bolt_count);
        widget_set_position(self->counters, widget_get_position(self->counters)[0] + (float)g_grid_label_x_shift,
                      widget_get_position(self->counters)[1], off, off);
        label_set_alignment(self->counters, 2);
        label_draw_pal(self->counters);
        sprintf(self->counter_texts, g_str_grid_label_format, GetLocalizedString(0xBCC), g_bolt_count);
        label_set_text(&self->status, GetLocalizedString(0xACF));
        label_set_text(&self->name_label, GetLocalizedString(0xACF));
        break;
    }
    label_draw_pal(&self->status);
    if (self->selected == sel) {
        widget_set_visible(&self->name_label, 1);
        widget_set_position(&self->name_label, (self->position)[0] + -117.0f,
                      (self->position)[1] + 3.0f, 0.0f, 0.0f);
        label_draw_pal(&self->name_label);
    }
    if (sel == 0) {
        int x = (self->position)[0];
        int y = (self->position)[1];
        AppendScreenRectPacket(x + g_grid_label_rect_left, y + g_grid_label_rect_top, x + g_grid_label_rect_right, y + g_grid_label_rect_bottom,
                      0x55F0C070, 0);
    }
}
