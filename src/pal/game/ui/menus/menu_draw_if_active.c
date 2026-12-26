#include "common.h"
#include "structs/ui_pal.h"

extern void sprite_draw(int *);
extern void list_menu_draw_cursor(int *);
extern void list_menu_draw_scroller(int);

/* Draws the list menu's elements, cursor, scroller and rows when it is active. */
void menu_draw_if_active_pal(UiListMenu *menu)
{
    if (menu->enabled != 0) {
        sprite_draw(&menu->back);
        sprite_draw(&menu->frame);
        list_menu_draw_cursor(menu);
        list_menu_draw_scroller((int)menu);
        menu_list_draw_rows(menu);
    }
}
