#include "common.h"
#include "structs/ui_us2.h"
#include "game/ui.h"
#include "game/math.h"

extern float g_tab_screen_list_offset_x __attribute__((sda));
extern float g_tab_screen_list_offset_y;
extern float g_tab_screen_list_setting_first __attribute__((sda));
extern float g_tab_screen_list_setting_second __attribute__((sda));

/* Updates the tab menu's list and plays a click when the selection changes. */
void tab_screen_update_list_us2(UiTabScreen *self, int arg)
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

extern f32 g_tab_screen_first_x __attribute__((sda));
extern f32 g_tab_screen_third_x __attribute__((sda));
extern f32 g_tab_screen_second_x __attribute__((sda));
extern f32 g_tab_screen_fourth_x __attribute__((sda));
extern f32 g_tab_screen_fifth_x __attribute__((sda));
extern f32 g_tab_screen_first_y;
extern f32 g_tab_screen_third_y;
extern f32 g_tab_screen_second_y;
extern f32 g_tab_screen_fourth_y;
extern f32 g_tab_screen_fifth_y;
extern void noop_a_any(void *a0);

/* Positions the tab menu's widgets, updates its list and cursor, and returns the selected value. */
int tab_screen_update_us2(UiTabScreen *self, int arg1)
{
    f32 *v;

    v = self->position;
    widget_set_position(self, g_tab_screen_first_x + v[0], g_tab_screen_first_y + v[1], 0.0f, 0.0f);
    v = self->position;
    widget_set_position(&self->inner, g_tab_screen_third_x + v[0], g_tab_screen_third_y + v[1], 0.0f, 0.0f);
    v = self->position;
    widget_set_position(&self->frame, g_tab_screen_second_x + v[0], g_tab_screen_second_y + v[1], 0.0f, 0.0f);
    v = self->position;
    widget_set_position(&self->border, g_tab_screen_fourth_x + v[0], g_tab_screen_fourth_y + v[1], 0.0f, 0.0f);
    v = self->position;
    widget_set_position(&self->title, g_tab_screen_fifth_x + v[0], g_tab_screen_fifth_y + v[1], 0.0f, 0.0f);

    *(int *)widget_get_colors(&self->cursor) = math_ping_pong_blend_values(0x60442D00, 0x70FFFEED, 20, 0, 0);
    tab_screen_update_list(self, arg1);
    tab_screen_position_cursor(self);
    noop_a_any(self);
    return self->selected[self->tab];
}
