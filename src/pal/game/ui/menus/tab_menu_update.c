#include "common.h"
#include "structs/ui_pal.h"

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
extern void widget_set_position(void *a0, f32 a1, f32 a2, f32 a3, f32 a4);
extern void *widget_get_colors(void *a0);
extern int math_ping_pong_blend_values_pal(int a0, int a1, int a2, int a3, int a4);
extern void tab_screen_update_list_pal(void *a0, int a1);
extern void tab_screen_update_cursor_pal(void *a0);
extern void ref_L00_003418C0_00(void *a0);

/* Updates the tab menu: places its widgets, updates the cursor and the list, and returns the selected entry (PAL). */
int tab_screen_update_pal(char *self, int input)
{
    f32 *position;

    position = ((UiTabScreen *)self)->position;
    widget_set_position(self, g_tab_screen_first_x + position[0], g_tab_screen_first_y + position[1], 0.0f, 0.0f);
    position = ((UiTabScreen *)self)->position;
    widget_set_position(&((UiTabScreen *)self)->inner, g_tab_screen_third_x + position[0], g_tab_screen_third_y + position[1], 0.0f, 0.0f);
    position = ((UiTabScreen *)self)->position;
    widget_set_position(&((UiTabScreen *)self)->frame, g_tab_screen_second_x + position[0], g_tab_screen_second_y + position[1], 0.0f, 0.0f);
    position = ((UiTabScreen *)self)->position;
    widget_set_position(&((UiTabScreen *)self)->border, g_tab_screen_fourth_x + position[0], g_tab_screen_fourth_y + position[1], 0.0f, 0.0f);
    position = ((UiTabScreen *)self)->position;
    widget_set_position(&((UiTabScreen *)self)->title, g_tab_screen_fifth_x + position[0], g_tab_screen_fifth_y + position[1], 0.0f, 0.0f);

    *(int *)widget_get_colors(&((UiTabScreen *)self)->cursor) = math_ping_pong_blend_values_pal(0x60442D00, 0x70FFFEED, 20, 0, 0);
    tab_screen_update_list_pal(self, input);
    tab_screen_update_cursor_pal(self);
    ref_L00_003418C0_00(self);
    return ((UiTabScreen *)self)->selected[*(int *)(self + 0x31C)];
}
