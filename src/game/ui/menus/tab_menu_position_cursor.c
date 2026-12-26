#include "common.h"
#include "structs/ui.h"

extern float g_tab_screen_cursor_step_y __attribute__((sda));
extern float g_tab_screen_cursor_base_y;
extern float g_tab_screen_cursor_offset_x __attribute__((sda));
extern void widget_set_position(void *, float, float, float, float);

/* Moves the tab cursor to the spot for the selected tab. */
void tab_screen_position_cursor(UiTabScreen *self)
{
    int index = self->tab;
    float *position = self->position;
    int *base = (int *)((char *)self + (index << 2));

    widget_set_position(&self->cursor, g_tab_screen_cursor_offset_x + position[0],
            (g_tab_screen_cursor_base_y + g_tab_screen_cursor_step_y * (float)base[0x6E]) + position[1],
            0.0f, 0.0f);
}

extern float g_tab_screen_list_offset_x __attribute__((sda));
extern float g_tab_screen_list_offset_y;
extern float g_tab_screen_list_setting_first __attribute__((sda));
extern float g_tab_screen_list_setting_second __attribute__((sda));
extern void option_list_set_position(void *, float, float);
extern void option_list_set_row_places(void *, int, int);
extern void *option_list_update(void *, int);
extern int option_list_get_selected(void *);
extern int math_ping_pong_blend_values(int, int, int, int, int);
/* Updates the scrolling list of the selected tab and plays a sound when the choice changes. */
void tab_screen_update_list(UiTabScreen *self, int arg)
{
    char *indices = (char *)self->selected;
    UiOptionList *child = &self->list;
    int old;
    float *position = self->position;
    option_list_set_position(child, position[0] + g_tab_screen_list_offset_x, position[1] + g_tab_screen_list_offset_y);
    option_list_set_row_places(child, (int)g_tab_screen_list_setting_first, (int)g_tab_screen_list_setting_second);
    option_list_update(child, arg);
    old = *(int *)(indices + (self->tab << 2));
    *(int *)(indices + (self->tab << 2)) = option_list_get_selected(child);
    indices += self->tab << 2;
    if (old != *(int *)indices)
        math_ping_pong_blend_values(0, 0, 1, 0, 1);
}

/* func_00341610 -- the object's index picks one of three per-index records.
   The first table is in the program's small data (reached through $gp), the
   second one in the program's data segment; both move with the program, so
   both are externs.  The retail's guard is an UNSIGNED comparison (sltiu), so
   a negative index takes the early return as well. */
extern int g_tab_screen_tab_values __attribute__((sda));
extern char g_tab_screen_records[];
extern void option_list_set_selected(void *, int);
extern void option_list_set_rows(unsigned char *, float *);
extern char *GetLocalizedString(int);
extern void label_set_text(void *, unsigned int);
extern void sprite_set_frame(void *, float);

/* Switches the menu to one of its three tabs and sets up the text, icon and entries for it. */
void tab_screen_switch_tab(UiTabScreen *self, int idx)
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
    label_set_text(&self->title, GetLocalizedString((idx == 0) ? 0x2D55 : ((idx == 1) ? 0x2D56 : 0x31FE)));
    sprite_set_frame(&self->back, scale);
    sprite_set_frame(&self->frame, scale);
    sprite_set_frame(&self->border, scale);
    self->tab = idx;
}
