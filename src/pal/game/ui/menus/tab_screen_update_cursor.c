#include "common.h"
#include "structs/ui_pal.h"
#include "game/ui.h"

extern float g_tab_screen_cursor_step_y __attribute__((sda));
extern float g_tab_screen_cursor_base_y;
extern float g_tab_screen_cursor_offset_x __attribute__((sda));

/* Moves the tab menu cursor to the row of the current tab selection (PAL). */
void tab_screen_update_cursor_pal(UiTabScreen *self)
{
    int index = self->tab;
    float *position = self->position;
    int *base = (int *)((u8 *)self + (index) * 4);

    widget_set_position(&self->cursor.base.position, g_tab_screen_cursor_offset_x + position[0],
            (g_tab_screen_cursor_base_y + g_tab_screen_cursor_step_y * (float)base[0x6E]) + position[1],
            0.0f, 0.0f);
}

extern float g_tab_screen_list_offset_x __attribute__((sda));
extern float g_tab_screen_list_offset_y;
extern float g_tab_screen_list_setting_first __attribute__((sda));
extern float g_tab_screen_list_setting_second __attribute__((sda));
extern void option_list_set_position_pal(void *, float, float);
extern void option_list_set_row_places_pal(void *, int, int);
extern void *option_list_update_pal(void *, int);
extern int option_list_get_selected_pal(void *);
extern int math_ping_pong_blend_values_pal(int, int, int, int, int);

/* Updates the tab menu list: positions it, handles input and plays a sound when the selection changes (PAL). */
void tab_screen_update_list_pal(UiTabScreen *self, int arg)
{
    char *indices = (char *)self->selected;
    UiOptionList *child = &self->list;
    int old;
    float *position = self->position;
    option_list_set_position_pal(child, position[0] + g_tab_screen_list_offset_x, position[1] + g_tab_screen_list_offset_y);
    option_list_set_row_places_pal(child, (int)g_tab_screen_list_setting_first, (int)g_tab_screen_list_setting_second);
    option_list_update_pal(child, arg);
    old = *(int *)(indices + (self->tab << 2));
    *(int *)(indices + (self->tab << 2)) = option_list_get_selected_pal(child);
    indices += self->tab << 2;
    if (old != *(int *)indices)
        math_ping_pong_blend_values_pal(0, 0, 1, 0, 1);
}
