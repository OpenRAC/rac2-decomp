#include "common.h"
#include "enums/text_id_us2.h"
#include "structs/ui_us2.h"
#include "game/save.h"
#include "game/render.h"
#include "game/text.h"


/* item_screen_update_labels_us2, the USA v2.00 copy of item_screen_update_labels: the same C with the text elements moved, new
   string ids, a local row offset in place of 16.0f, and the highlight offsets read from data. */

extern void label_set_text(void *, char *);
extern int sprintf(char *, const char *, ...);
extern void label_set_alignment(void *, int);
extern void label_draw_us2(void *);
extern int count_platinum_bolts_us2(void);
extern float *widget_get_position(void *);
extern void widget_set_position(void *, float, float, float, float);
extern void widget_set_visible(void *, int);
extern char g_str_string_format[], g_str_count_format[], g_str_grid_label_format[];
extern short g_crystals;
extern int g_moonstones;
extern int g_bolt_count;
extern int g_grid_label_x_shift __attribute__((sda));
extern int g_grid_label_rect_left __attribute__((sda));
extern int g_grid_label_rect_top;
extern int g_grid_label_rect_right __attribute__((sda));
extern int g_grid_label_rect_bottom;
extern int g_child_offset_x __attribute__((sda));
extern int g_child_offset_y;

void item_screen_update_labels_us2(UiItemScreen *menu)
{
    int sel = 0;
    int yoff;

    if (menu->group == 3)
        sel = menu->column + menu->row * 2;
    menu->counter_texts[1][0] = 0;
    menu->counter_texts[2][0] = 0;
    yoff = 16;
    label_set_text(&menu->status, GetLocalizedString(TEXT_PLATINUM_BOLT));
    switch (sel) {
    case 0:
        label_set_text(&menu->name_label, GetLocalizedString(TEXT_PLATINUM_BOLT));
        sprintf(menu->counter_texts, g_str_string_format, GetLocalizedString(TEXT_FOUND));
        label_set_alignment(menu->counters, 0);
        label_draw_us2(menu->counters);
        sprintf(menu->counter_texts, g_str_count_format, count_platinum_bolts_us2());
        widget_set_position(menu->counters, widget_get_position(menu->counters)[0] + (float)g_grid_label_x_shift,
                      widget_get_position(menu->counters)[1], 0.0f, 0.0f);
        label_set_alignment(menu->counters, 2);
        label_draw_us2(menu->counters);
        sprintf(menu->counter_texts[1], g_str_string_format, GetLocalizedString(TEXT_USED));
        label_set_alignment(&menu->counters[1], 0);
        label_draw_us2(&menu->counters[1]);
        sprintf(menu->counter_texts[1], g_str_count_format, count_spent_platinum_bolts());
        widget_set_position(&menu->counters[1], widget_get_position(&menu->counters[1])[0] + (float)g_grid_label_x_shift,
                      widget_get_position(&menu->counters[1])[1], 0.0f, 0.0f);
        label_set_alignment(&menu->counters[1], 2);
        label_draw_us2(&menu->counters[1]);
        sprintf(menu->counter_texts[2], g_str_string_format, GetLocalizedString(TEXT_REMAIN));
        label_set_alignment(&menu->counters[2], 0);
        label_draw_us2(&menu->counters[2]);
        sprintf(menu->counter_texts[2], g_str_count_format, count_free_platinum_bolts());
        widget_set_position(&menu->counters[2], widget_get_position(&menu->counters[2])[0] + (float)g_grid_label_x_shift,
                      widget_get_position(&menu->counters[2])[1], 0.0f, 0.0f);
        label_set_alignment(&menu->counters[2], 2);
        label_draw_us2(&menu->counters[2]);
        break;
    case 1:
        sprintf(menu->counter_texts, g_str_string_format, GetLocalizedString(TEXT_FOUND));
        label_set_alignment(menu->counters, 0);
        label_draw_us2(menu->counters);
        sprintf(menu->counter_texts, g_str_count_format, g_crystals);
        widget_set_position(menu->counters, widget_get_position(menu->counters)[0] + (float)g_grid_label_x_shift,
                      widget_get_position(menu->counters)[1] + (float)yoff, 0.0f, 0.0f);
        label_set_alignment(menu->counters, 2);
        label_draw_us2(menu->counters);
        label_set_text(&menu->status, GetLocalizedString(TEXT_CRYSTALS));
        label_set_text(&menu->name_label, GetLocalizedString(TEXT_CRYSTALS));
        break;
    case 2:
        sprintf(menu->counter_texts, g_str_string_format, GetLocalizedString(TEXT_FOUND));
        label_set_alignment(menu->counters, 0);
        label_draw_us2(menu->counters);
        sprintf(menu->counter_texts, g_str_count_format, g_moonstones);
        widget_set_position(menu->counters, widget_get_position(menu->counters)[0] + (float)g_grid_label_x_shift,
                      widget_get_position(menu->counters)[1] + (float)yoff, 0.0f, 0.0f);
        label_set_alignment(menu->counters, 2);
        label_draw_us2(menu->counters);
        label_set_text(&menu->status, GetLocalizedString(TEXT_MOONSTONES));
        label_set_text(&menu->name_label, GetLocalizedString(TEXT_MOONSTONES));
        break;
    case 3:
        sprintf(menu->counter_texts, g_str_string_format, GetLocalizedString(TEXT_FOUND));
        label_set_alignment(menu->counters, 0);
        label_draw_us2(menu->counters);
        sprintf(menu->counter_texts, g_str_count_format, g_bolt_count);
        widget_set_position(menu->counters, widget_get_position(menu->counters)[0] + (float)g_grid_label_x_shift,
                      widget_get_position(menu->counters)[1] + (float)yoff, 0.0f, 0.0f);
        label_set_alignment(menu->counters, 2);
        label_draw_us2(menu->counters);
        sprintf(menu->counter_texts, g_str_grid_label_format, GetLocalizedString(TEXT_FOUND), g_bolt_count);
        label_set_text(&menu->status, GetLocalizedString(TEXT_RARITANIUM));
        label_set_text(&menu->name_label, GetLocalizedString(TEXT_RARITANIUM));
        break;
    }
    label_draw_us2(&menu->status);
    if (menu->selected == sel) {
        widget_set_visible(&menu->name_label, 1);
        widget_set_position(&menu->name_label, (float)g_child_offset_x + menu->position[0],
                      (float)g_child_offset_y + menu->position[1], 0.0f, 0.0f);
        label_draw_us2(&menu->name_label);
    }
    if (sel == 0) {
        int x = menu->position[0];
        int y = menu->position[1];
        AppendScreenRectPacket(x + g_grid_label_rect_left, y + g_grid_label_rect_top, x + g_grid_label_rect_right, y + g_grid_label_rect_bottom,
                      0x55F0C070, 0);
    }
}
