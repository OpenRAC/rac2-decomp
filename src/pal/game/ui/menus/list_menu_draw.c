#include "common.h"
#include "structs/ui_pal.h"
#include "game/moby.h"
#include "game/ui.h"

/* Draws the list menu's elements, cursor, scroller and rows when it is active. */
void list_menu_draw_pal(UiListMenu *menu)
{
    if (menu->enabled != 0) {
        sprite_draw(&menu->back);
        sprite_draw(&menu->frame);
        list_menu_draw_cursor(menu);
        list_menu_draw_scroller((int)menu);
        menu_list_draw_rows(menu);
    }
}
