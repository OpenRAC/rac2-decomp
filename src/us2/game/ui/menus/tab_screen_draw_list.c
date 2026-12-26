#include "common.h"
#include "structs/ui_us2.h"
#include "game/particles.h"
#include "game/moby.h"

void option_list_draw_rows(int);
void option_list_draw_rows(int menu);

/* Draws the rows of the tab menu's list. */
void tab_screen_draw_list_us2(UiTabScreen *menu)
{
  option_list_draw_rows(&menu->list);
  return;
}


extern void label_draw_us2(char *);
extern void tab_screen_draw_part(char *);
extern void func_00341A68_1(char *);
extern void tab_screen_draw_icons(char *);

/* Reads a word at +544 of the object; returns when it is zero, otherwise calls a repeated callee four times with the object and the objects at +152, +76 and +228, then one callee each with +464, the object, the object and the object. */
void tab_screen_draw_us2(UiTabScreen *menu)
{
    if (menu->enabled == 0)
        return;
    sprite_draw(&menu->back);
    sprite_draw(&menu->inner);
    sprite_draw(&menu->frame);
    sprite_draw(&menu->border);
    label_draw_us2(&menu->title);
    tab_screen_draw_part(menu);
    func_00341A68_1(menu);
    tab_screen_draw_icons(menu);
}

/* Constructs the sub-objects of a small list menu and returns it. */
char *small_list_menu_construct_us2(UiSmallListMenu *menu) {
    extern unsigned long long option_list_construct(void *);
    option_list_construct(&menu->list);
    sprite_construct(&menu->back);
    sprite_construct(&menu->frame);
    return menu;
}
