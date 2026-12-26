#include "common.h"
#include "structs/ui.h"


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

/* This call target is not the unrelated function at Aranos 0x004370F8. */
extern void ref_L00_003418C0_00(void *a0);

/* Updates the tabbed menu each frame: places its parts, sets the cursor color and returns the selected entry. */
int tab_screen_update(char *self, int arg1)
{
    f32 *v;

    v = ((UiTabScreen *)self)->position;
    func_00335E38_1(self, g_tab_screen_first_x + v[0], g_tab_screen_first_y + v[1], 0.0f, 0.0f);
    v = ((UiTabScreen *)self)->position;
    func_00335E38_1(&((UiTabScreen *)self)->inner, g_tab_screen_third_x + v[0], g_tab_screen_third_y + v[1], 0.0f, 0.0f);
    v = ((UiTabScreen *)self)->position;
    func_00335E38_1(&((UiTabScreen *)self)->frame, g_tab_screen_second_x + v[0], g_tab_screen_second_y + v[1], 0.0f, 0.0f);
    v = ((UiTabScreen *)self)->position;
    func_00335E38_1(&((UiTabScreen *)self)->border, g_tab_screen_fourth_x + v[0], g_tab_screen_fourth_y + v[1], 0.0f, 0.0f);
    v = ((UiTabScreen *)self)->position;
    func_00335E38_1(&((UiTabScreen *)self)->title, g_tab_screen_fifth_x + v[0], g_tab_screen_fifth_y + v[1], 0.0f, 0.0f);

    *(int *)func_00335E20_1(&((UiTabScreen *)self)->cursor) = math_ping_pong_blend_values(0x60442D00, 0x70FFFEED, 20, 0, 0);
    tab_screen_update_list(self, arg1);
    tab_screen_position_cursor(self);
    ref_L00_003418C0_00(self);
    return ((UiTabScreen *)self)->selected[*(int *)(self + 764)];
}

extern void sprite_draw(void *);

/* Draws one part of the tabbed menu. */
void tab_screen_draw_part(UiTabScreen *object) {
    sprite_draw(&object->cursor);
}
