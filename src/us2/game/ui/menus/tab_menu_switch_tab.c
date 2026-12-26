#include "common.h"
#include "structs/ui_us2.h"

extern int g_tab_screen_tab_values __attribute__((sda));
extern char g_tab_screen_records[];
extern void option_list_set_selected(void *, int);
extern void option_list_set_rows(unsigned char *, float *);
extern char *GetLocalizedString(int);
extern void label_set_text(void *, unsigned int);
extern void sprite_set_frame(void *, float);

/* Switches a tab menu to the given tab: loads its records, title and look. */
void tab_screen_switch_tab_us2(UiTabScreen *self, int tab_index)
{
    float *records;
    float tab_value;
    UiOptionList *child;
    if ((unsigned int)tab_index > 2) return;
    self->tab_icon = ((int *)&g_tab_screen_tab_values)[tab_index];
    *(int *)&self->tab_icons = (int)(g_tab_screen_records + tab_index * 0x20);
    self->icon_count = (tab_index == 0) ? 7 : ((tab_index == 1) ? 8 : 6);
    if (tab_index != 0) {
        if (tab_index == 2) tab_value = 2.0f;
        else tab_value = 1.0f;
    } else {
        tab_value = 0.0f;
    }
    child = &self->list;
    {
        int *tab_slots = (int *)((char *)self + tab_index * 4);
        option_list_set_selected(child, tab_slots[0x6E]);
    }
    records = (tab_index == 0) ? (float *)self->tab_rows[0] : ((tab_index == 1) ? (float *)self->tab_rows[1] : (float *)self->tab_rows[2]);
    option_list_set_rows(child, records);
    label_set_text(&self->title, GetLocalizedString((tab_index == 0) ? 0x2BEB : ((tab_index == 1) ? 0x2BEC : 0x3094)));
    sprite_set_frame(&self->back, tab_value);
    sprite_set_frame(&self->frame, tab_value);
    sprite_set_frame(&self->border, tab_value);
    self->tab = tab_index;
}

extern float g_tab_screen_cursor_step_y __attribute__((sda));
extern float g_tab_screen_cursor_base_y;
extern float g_tab_screen_cursor_offset_x __attribute__((sda));
extern void widget_set_position(void *, float, float, float, float);

/* Moves the cursor to the selected row of the current tab. */
void tab_screen_position_cursor_us2(UiTabScreen *self)
{
    int index = self->tab;
    float *v = self->position;
    int *base = (int *)((char *)self + (index << 2));

    widget_set_position(&self->cursor, g_tab_screen_cursor_offset_x + v[0],
            (g_tab_screen_cursor_base_y + g_tab_screen_cursor_step_y * (float)base[0x6E]) + v[1],
            0.0f, 0.0f);
}
