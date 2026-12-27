#include "common.h"
#include "structs/ui_us2.h"
#include "game/text.h"
#include "game/particles.h"
#include "game/ui.h"

extern int g_tab_screen_tab_values __attribute__((sda));
extern char g_tab_screen_records[];

/* Switches a tab menu to the given tab: loads its records, title and look. */
void tab_screen_switch_tab_us2(UiTabScreen *self, int idx)
{
    float *records;
    float scale;
    UiOptionList *child;
    if ((unsigned int)idx > 2) return;
    self->tab_icon = ((int *)&g_tab_screen_tab_values)[idx];
    *(int *)&self->tab_icons = (int)(g_tab_screen_records + idx * 0x20);
    self->icon_count = (idx == 0) ? 7 : ((idx == 1) ? 8 : 6);
    if (idx != 0) {
        if (idx == 2) scale = 2.0f;
        else scale = 1.0f;
    } else {
        scale = 0.0f;
    }
    child = &self->list;
    {
        int *p = (int *)((char *)self + idx * 4);
        option_list_set_selected(child, p[0x6E]);
    }
    records = (idx == 0) ? (float *)self->tab_rows[0] : ((idx == 1) ? (float *)self->tab_rows[1] : (float *)self->tab_rows[2]);
    option_list_set_rows(child, records);
    label_set_text(&self->title, GetLocalizedString((idx == 0) ? 0x2BEB : ((idx == 1) ? 0x2BEC : 0x3094)));
    sprite_set_frame(&self->back, scale);
    sprite_set_frame(&self->frame, scale);
    sprite_set_frame(&self->border, scale);
    self->tab = idx;
}

extern float g_tab_screen_cursor_step_y __attribute__((sda));
extern float g_tab_screen_cursor_base_y;
extern float g_tab_screen_cursor_offset_x __attribute__((sda));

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
