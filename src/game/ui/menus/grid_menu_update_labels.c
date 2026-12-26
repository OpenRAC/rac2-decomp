#include "common.h"
#include "structs/ui.h"

extern char *GetLocalizedString(int);
extern void label_set_text(void *, char *);
extern int sprintf(char *, const char *, ...);
extern void label_set_alignment(void *, int);
extern void label_draw(void *);
extern int save_count_filled_slots(void);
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

/* Updates the texts of the grid menu for the selected entry, such as counts and descriptions, and draws the cursor box. */
void item_screen_update_labels(UiItemScreen *menu)
{
    int sel = 0;
    float zero;

    if (menu->group == 3)
        sel = menu->column + menu->row * 2;
    menu->counter_texts[1][0] = 0;
    menu->counter_texts[2][0] = 0;
    label_set_text(&menu->status, GetLocalizedString(0xAD2));
    switch (sel) {
    case 0:
        label_set_text(&menu->name_label, GetLocalizedString(0xAD2));
        zero = 0.0f;
        sprintf(menu->counter_texts, g_str_string_format, GetLocalizedString(0x2DBB));
        label_set_alignment(menu->counters, 0);
        label_draw(menu->counters);
        sprintf(menu->counter_texts, g_str_count_format, save_count_filled_slots());
        widget_set_position(menu->counters, widget_get_position(menu->counters)[0] + (float)g_grid_label_x_shift,
                      widget_get_position(menu->counters)[1], zero, zero);
        label_set_alignment(menu->counters, 2);
        label_draw(menu->counters);
        sprintf(menu->counter_texts[1], g_str_string_format, GetLocalizedString(0x2DBC));
        label_set_alignment(&menu->counters[1], 0);
        label_draw(&menu->counters[1]);
        sprintf(menu->counter_texts[1], g_str_count_format, save_get_baseline_count());
        widget_set_position(&menu->counters[1], widget_get_position(&menu->counters[1])[0] + (float)g_grid_label_x_shift,
                      widget_get_position(&menu->counters[1])[1], zero, zero);
        label_set_alignment(&menu->counters[1], 2);
        label_draw(&menu->counters[1]);
        sprintf(menu->counter_texts[2], g_str_string_format, GetLocalizedString(0x2DBD));
        label_set_alignment(&menu->counters[2], 0);
        label_draw(&menu->counters[2]);
        sprintf(menu->counter_texts[2], g_str_count_format, save_count_items_above_baseline());
        widget_set_position(&menu->counters[2], widget_get_position(&menu->counters[2])[0] + (float)g_grid_label_x_shift,
                      widget_get_position(&menu->counters[2])[1], zero, zero);
        label_set_alignment(&menu->counters[2], 2);
        label_draw(&menu->counters[2]);
        break;
    case 1:
        sprintf(menu->counter_texts, g_str_string_format, GetLocalizedString(0x2DBB));
        label_set_alignment(menu->counters, 0);
        label_draw(menu->counters);
        sprintf(menu->counter_texts, g_str_count_format, g_orb_counter);
        widget_set_position(menu->counters, widget_get_position(menu->counters)[0] + (float)g_grid_label_x_shift,
                      widget_get_position(menu->counters)[1] + 16.0f, 0.0f, 0.0f);
        label_set_alignment(menu->counters, 2);
        label_draw(menu->counters);
        label_set_text(&menu->status, GetLocalizedString(0xAD1));
        label_set_text(&menu->name_label, GetLocalizedString(0xAD1));
        break;
    case 2:
        sprintf(menu->counter_texts, g_str_string_format, GetLocalizedString(0x2DBB));
        label_set_alignment(menu->counters, 0);
        label_draw(menu->counters);
        sprintf(menu->counter_texts, g_str_count_format, g_mode_setting_value);
        widget_set_position(menu->counters, widget_get_position(menu->counters)[0] + (float)g_grid_label_x_shift,
                      widget_get_position(menu->counters)[1] + 16.0f, 0.0f, 0.0f);
        label_set_alignment(menu->counters, 2);
        label_draw(menu->counters);
        label_set_text(&menu->status, GetLocalizedString(0xAD0));
        label_set_text(&menu->name_label, GetLocalizedString(0xAD0));
        break;
    case 3:
        sprintf(menu->counter_texts, g_str_string_format, GetLocalizedString(0x2DBB));
        label_set_alignment(menu->counters, 0);
        label_draw(menu->counters);
        sprintf(menu->counter_texts, g_str_count_format, g_bolt_count);
        widget_set_position(menu->counters, widget_get_position(menu->counters)[0] + (float)g_grid_label_x_shift,
                      widget_get_position(menu->counters)[1] + 16.0f, 0.0f, 0.0f);
        label_set_alignment(menu->counters, 2);
        label_draw(menu->counters);
        sprintf(menu->counter_texts, g_str_grid_label_format, GetLocalizedString(0x2DBB), g_bolt_count);
        label_set_text(&menu->status, GetLocalizedString(0xACF));
        label_set_text(&menu->name_label, GetLocalizedString(0xACF));
        break;
    }
    label_draw(&menu->status);
    if (menu->selected == sel) {
        widget_set_visible(&menu->name_label, 1);
        widget_set_position(&menu->name_label, (menu->position)[0] + -117.0f,
                      (menu->position)[1] + 3.0f, 0.0f, 0.0f);
        label_draw(&menu->name_label);
    }
    if (sel == 0) {
        int x = (menu->position)[0];
        int y = (menu->position)[1];
        AppendScreenRectPacket(x + g_grid_label_rect_left, y + g_grid_label_rect_top, x + g_grid_label_rect_right, y + g_grid_label_rect_bottom,
                      0x55F0C070, 0);
    }
}
