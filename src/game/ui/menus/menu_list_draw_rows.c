#include "common.h"
#include "structs/ui.h"

extern float g_menu_list_row_offset_x __attribute__((sda));

extern float g_menu_list_row_offset_y;

extern float g_menu_list_row_height __attribute__((sda));

extern void func_00335E38_5(void *, float, float, float, float);

extern void icon_set(void *, int, int);

extern void func_00336828_1(void *);

/* Draws the rows of a menu list one under the other, giving the fourth row a different label. */
void menu_list_draw_rows(UiListMenu *menu)
{
    int row;

    for (row = 0; row < menu->icon_count; row++) {
        float *origin = (float *)(int)menu->position;
        int labelId;

        func_00335E38_5(&menu->icon, origin[0] + g_menu_list_row_offset_x,
                (origin[1] + g_menu_list_row_offset_y) + g_menu_list_row_height * (float)row, 0.0f, 0.0f);
        if (row == 3)
            labelId = 0xEA9E;
        else
            labelId = 0xEAA6;
        menu->icon_id = labelId;
        icon_set(&menu->icon, labelId, ((int *)(int)menu->icon_frames)[row]);
        func_00336828_1(&menu->icon);
    }
}

extern void sprite_draw(int *);
extern void list_menu_draw_cursor(int *);
extern void list_menu_draw_scroller(int);

/* Draws the menu, but only when it is switched on. */
void menu_draw_if_active(UiListMenu *menu)
{
    if (menu->enabled != 0) {
        sprite_draw(&menu->back);
        sprite_draw(&menu->frame);
        list_menu_draw_cursor(menu);
        list_menu_draw_scroller((int)menu);
        menu_list_draw_rows(menu);
    }
}
