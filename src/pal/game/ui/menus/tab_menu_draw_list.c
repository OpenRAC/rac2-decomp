#include "common.h"
#include "structs/ui_pal.h"

void option_list_draw_rows(int);
void option_list_draw_rows(int param_1);

/* Draws the list of the tab menu (PAL). */
void tab_screen_draw_list_pal(UiTabScreen *self)
{
  option_list_draw_rows(&self->list);
  return;
}


extern void func_00336320_6(char *);
extern void func_00336A78_7(char *);
extern void tab_screen_draw_part(char *);
extern void func_00341A68_1(char *);
extern void tab_screen_draw_icons(char *);

/* Reads a word at +544 of the object; returns when it is zero, otherwise calls a repeated callee four times with the object and the objects at +152, +76 and +228, then one callee each with +464, the object, the object and the object. */
void tab_screen_draw_pal(UiTabScreen *self)
{
    if (self->enabled == 0)
        return;
    func_00336320_6(&self->back);
    func_00336320_6(&self->inner);
    func_00336320_6(&self->frame);
    func_00336320_6(&self->border);
    func_00336A78_7(&self->title);
    tab_screen_draw_part(self);
    func_00341A68_1(self);
    tab_screen_draw_icons(self);
}

/* Constructs the widgets of the small list menu and returns the menu pointer (PAL). */
char *small_list_menu_construct_pal(UiSmallListMenu *self) {
    extern unsigned long long option_list_construct(void *);
    extern void *sprite_construct(char *);
    option_list_construct(&self->list);
    sprite_construct(&self->back);
    sprite_construct(&self->frame);
    return self;
}

