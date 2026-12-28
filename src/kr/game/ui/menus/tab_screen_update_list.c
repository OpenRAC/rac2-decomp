#include "common.h"
#include "structs/ui_kr.h"
#include "game/ui.h"
#include "game/math.h"

extern void option_list_set_position_kr(struct UiOptionList *menu, float pos_x, float pos_y);
extern void menu_set_words_b8_bc_kr(struct UiOptionList *menu, int first, int second);
extern int option_list_update_kr(struct UiOptionList *menu, int buttons);
extern int menu_get_word_60_kr(void *menu);
extern void tab_screen_update_list_kr(struct UiTabScreen *self, int arg);
extern void tab_screen_position_cursor_kr(struct UiTabScreen *self);

extern float g_tab_screen_list_offset_x __attribute__((sda));
extern float g_tab_screen_list_offset_y;
extern float g_tab_screen_list_setting_first __attribute__((sda));
extern float g_tab_screen_list_setting_second __attribute__((sda));

/* Updates the tab menu's list and plays a click when the selection changes. */
void tab_screen_update_list_kr(UiTabScreen *self, int arg)
{
    char *indices = (char *)self->selected;
    UiOptionList *child = &self->list;
    int old;
    float *position = self->position;
    option_list_set_position_kr(child, position[0] + g_tab_screen_list_offset_x, position[1] + g_tab_screen_list_offset_y);
    menu_set_words_b8_bc_kr(child, (int)g_tab_screen_list_setting_first, (int)g_tab_screen_list_setting_second);
    option_list_update_kr(child, arg);
    old = *(int *)(indices + (self->tab << 2));
    *(int *)(indices + (self->tab << 2)) = menu_get_word_60_kr(child);
    indices += self->tab << 2;
    if (old != *(int *)indices)
        color_ping_pong(0, 0, 1, 0, 1);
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
int tab_screen_update_kr(UiTabScreen *self, int arg1)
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

    *(int *)widget_get_colors(&self->cursor) = color_ping_pong(0x60442D00, 0x70FFFEED, 20, 0, 0);
    tab_screen_update_list_kr(self, arg1);
    tab_screen_position_cursor_kr(self);
    noop_a_any(self);
    return self->selected[self->tab];
}
