#include "common.h"
#include "structs/ui_us2.h"

extern float g_tab_screen_list_offset_x __attribute__((sda));
extern float g_tab_screen_list_offset_y;
extern float g_tab_screen_list_setting_first __attribute__((sda));
extern float g_tab_screen_list_setting_second __attribute__((sda));
extern void option_list_set_position(void *, float, float);
extern void option_list_set_row_places(void *, int, int);
extern void *option_list_update(void *, int);
extern int option_list_get_selected(void *);
extern int math_ping_pong_blend_values(int, int, int, int, int);

/* Updates the tab menu's list and plays a click when the selection changes. */
void tab_screen_update_list_us2(UiTabScreen *self, int buttons)
{
    char *indices = (char *)self->selected;
    UiOptionList *child = &self->list;
    int old_index;
    float *position = self->position;
    option_list_set_position(child, position[0] + g_tab_screen_list_offset_x, position[1] + g_tab_screen_list_offset_y);
    option_list_set_row_places(child, (int)g_tab_screen_list_setting_first, (int)g_tab_screen_list_setting_second);
    option_list_update(child, buttons);
    old_index = *(int *)(indices + (self->tab << 2));
    *(int *)(indices + (self->tab << 2)) = option_list_get_selected(child);
    indices += self->tab << 2;
    if (old_index != *(int *)indices)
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
extern void func_00335E38_1(void *a0, f32 a1, f32 a2, f32 a3, f32 a4);
extern void *func_00335E20_1(void *a0);
extern int math_ping_pong_blend_values(int a0, int a1, int a2, int a3, int a4);
extern void tab_screen_update_list(void *a0, int a1);
extern void tab_screen_position_cursor(void *a0);
extern void ref_L00_003418C0_00(void *a0);

/* Positions the tab menu's widgets, updates its list and cursor, and returns the selected value. */
int tab_screen_update_us2(char *self, int buttons)
{
    f32 *position;

    position = ((UiTabScreen *)self)->position;
    func_00335E38_1(self, g_tab_screen_first_x + position[0], g_tab_screen_first_y + position[1], 0.0f, 0.0f);
    position = ((UiTabScreen *)self)->position;
    func_00335E38_1(&((UiTabScreen *)self)->inner, g_tab_screen_third_x + position[0], g_tab_screen_third_y + position[1], 0.0f, 0.0f);
    position = ((UiTabScreen *)self)->position;
    func_00335E38_1(&((UiTabScreen *)self)->frame, g_tab_screen_second_x + position[0], g_tab_screen_second_y + position[1], 0.0f, 0.0f);
    position = ((UiTabScreen *)self)->position;
    func_00335E38_1(&((UiTabScreen *)self)->border, g_tab_screen_fourth_x + position[0], g_tab_screen_fourth_y + position[1], 0.0f, 0.0f);
    position = ((UiTabScreen *)self)->position;
    func_00335E38_1(&((UiTabScreen *)self)->title, g_tab_screen_fifth_x + position[0], g_tab_screen_fifth_y + position[1], 0.0f, 0.0f);

    *(int *)func_00335E20_1(&((UiTabScreen *)self)->cursor) = math_ping_pong_blend_values(0x60442D00, 0x70FFFEED, 20, 0, 0);
    tab_screen_update_list(self, buttons);
    tab_screen_position_cursor(self);
    ref_L00_003418C0_00(self);
    return ((UiTabScreen *)self)->selected[*(int *)(self + 0x31C)];
}
