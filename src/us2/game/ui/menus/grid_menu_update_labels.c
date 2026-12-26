#include "common.h"
#include "structs/ui_us2.h"

/* func_US2_00345890, the USA v2.00 copy of func_00344938: the same C with the text elements moved, new
   string ids, a local row offset in place of 16.0f, and the highlight offsets read from data. */

extern char *GetLocalizedString(int);
extern void label_set_text(void *, char *);
extern int sprintf(char *, const char *, ...);
extern void label_set_alignment(void *, int);
extern void label_draw_us2(void *);
extern int save_count_filled_slots_us2(void);
extern int save_get_baseline_count(void);
extern int save_count_items_above_baseline(void);
extern float *widget_get_position(void *);
extern void widget_set_position(void *, float, float, float, float);
extern void widget_set_visible(void *, int);
extern void AppendScreenRectPacket(int, int, int, int, unsigned long, int);
extern char g_str_string_format[], g_str_count_format[], g_str_grid_label_format[];
extern short g_orb_counter;
extern int g_mode_setting_value;
extern int g_bolt_count;
extern int g_grid_label_x_shift __attribute__((sda));
extern int g_grid_label_rect_left __attribute__((sda));
extern int g_grid_label_rect_top;
extern int g_grid_label_rect_right __attribute__((sda));
extern int g_grid_label_rect_bottom;
extern int g_child_offset_x __attribute__((sda));
extern int g_child_offset_y;

void item_screen_update_labels_us2(UiItemScreen *self)
{
    int sel = 0;
    int yoff;
    float zero;

    if (self->group == 3)
        sel = self->column + self->row * 2;
    self->counter_texts[1][0] = 0;
    self->counter_texts[2][0] = 0;
    yoff = 16;
    label_set_text(&self->status, GetLocalizedString(0x333E));
    switch (sel) {
    case 0:
        label_set_text(&self->name_label, GetLocalizedString(0x333E));
        zero = 0.0f;
        sprintf(self->counter_texts, g_str_string_format, GetLocalizedString(0x2C51));
        label_set_alignment(self->counters, 0);
        label_draw_us2(self->counters);
        sprintf(self->counter_texts, g_str_count_format, save_count_filled_slots_us2());
        widget_set_position(self->counters, widget_get_position(self->counters)[0] + (float)g_grid_label_x_shift,
                      widget_get_position(self->counters)[1], zero, zero);
        label_set_alignment(self->counters, 2);
        label_draw_us2(self->counters);
        sprintf(self->counter_texts[1], g_str_string_format, GetLocalizedString(0x2C52));
        label_set_alignment(&self->counters[1], 0);
        label_draw_us2(&self->counters[1]);
        sprintf(self->counter_texts[1], g_str_count_format, save_get_baseline_count());
        widget_set_position(&self->counters[1], widget_get_position(&self->counters[1])[0] + (float)g_grid_label_x_shift,
                      widget_get_position(&self->counters[1])[1], zero, zero);
        label_set_alignment(&self->counters[1], 2);
        label_draw_us2(&self->counters[1]);
        sprintf(self->counter_texts[2], g_str_string_format, GetLocalizedString(0x2C53));
        label_set_alignment(&self->counters[2], 0);
        label_draw_us2(&self->counters[2]);
        sprintf(self->counter_texts[2], g_str_count_format, save_count_items_above_baseline());
        widget_set_position(&self->counters[2], widget_get_position(&self->counters[2])[0] + (float)g_grid_label_x_shift,
                      widget_get_position(&self->counters[2])[1], zero, zero);
        label_set_alignment(&self->counters[2], 2);
        label_draw_us2(&self->counters[2]);
        break;
    case 1:
        sprintf(self->counter_texts, g_str_string_format, GetLocalizedString(0x2C51));
        label_set_alignment(self->counters, 0);
        label_draw_us2(self->counters);
        sprintf(self->counter_texts, g_str_count_format, g_orb_counter);
        widget_set_position(self->counters, widget_get_position(self->counters)[0] + (float)g_grid_label_x_shift,
                      widget_get_position(self->counters)[1] + (float)yoff, 0.0f, 0.0f);
        label_set_alignment(self->counters, 2);
        label_draw_us2(self->counters);
        label_set_text(&self->status, GetLocalizedString(0x333C));
        label_set_text(&self->name_label, GetLocalizedString(0x333C));
        break;
    case 2:
        sprintf(self->counter_texts, g_str_string_format, GetLocalizedString(0x2C51));
        label_set_alignment(self->counters, 0);
        label_draw_us2(self->counters);
        sprintf(self->counter_texts, g_str_count_format, g_mode_setting_value);
        widget_set_position(self->counters, widget_get_position(self->counters)[0] + (float)g_grid_label_x_shift,
                      widget_get_position(self->counters)[1] + (float)yoff, 0.0f, 0.0f);
        label_set_alignment(self->counters, 2);
        label_draw_us2(self->counters);
        label_set_text(&self->status, GetLocalizedString(0x333B));
        label_set_text(&self->name_label, GetLocalizedString(0x333B));
        break;
    case 3:
        sprintf(self->counter_texts, g_str_string_format, GetLocalizedString(0x2C51));
        label_set_alignment(self->counters, 0);
        label_draw_us2(self->counters);
        sprintf(self->counter_texts, g_str_count_format, g_bolt_count);
        widget_set_position(self->counters, widget_get_position(self->counters)[0] + (float)g_grid_label_x_shift,
                      widget_get_position(self->counters)[1] + (float)yoff, 0.0f, 0.0f);
        label_set_alignment(self->counters, 2);
        label_draw_us2(self->counters);
        sprintf(self->counter_texts, g_str_grid_label_format, GetLocalizedString(0x2C51), g_bolt_count);
        label_set_text(&self->status, GetLocalizedString(0x333A));
        label_set_text(&self->name_label, GetLocalizedString(0x333A));
        break;
    }
    label_draw_us2(&self->status);
    if (self->selected == sel) {
        widget_set_visible(&self->name_label, 1);
        widget_set_position(&self->name_label, (float)g_child_offset_x + (self->position)[0],
                      (float)g_child_offset_y + (self->position)[1], 0.0f, 0.0f);
        label_draw_us2(&self->name_label);
    }
    if (sel == 0) {
        int x = (self->position)[0];
        int y = (self->position)[1];
        AppendScreenRectPacket(x + g_grid_label_rect_left, y + g_grid_label_rect_top, x + g_grid_label_rect_right, y + g_grid_label_rect_bottom,
                      0x55F0C070, 0);
    }
}
