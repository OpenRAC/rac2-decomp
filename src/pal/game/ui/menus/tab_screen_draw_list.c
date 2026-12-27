#include "common.h"
#include "structs/ui_pal.h"
#include "game/particles.h"
#include "game/moby.h"
#include "game/ui.h"

void option_list_draw_rows(int);
void option_list_draw_rows(int menu);

/* Draws the rows of the tab menu's list. */
void tab_screen_draw_list_pal(UiTabScreen *menu)
{
  option_list_draw_rows(&menu->list);
  return;
}

extern void label_draw_pal(char *);
extern void func_00341A68_1(char *);

/* Reads a word at +544 of the object; returns when it is zero, otherwise calls a repeated callee four times with the object and the objects at +152, +76 and +228, then one callee each with +464, the object, the object and the object. */
void tab_screen_draw_pal(UiTabScreen *self)
{
    if (self->enabled == 0)
        return;
    sprite_draw(&self->back);
    sprite_draw(&self->inner);
    sprite_draw(&self->frame);
    sprite_draw(&self->border);
    label_draw_pal(&self->title);
    tab_screen_draw_part(self);
    func_00341A68_1(self);
    tab_screen_draw_icons(self);
}

/* Constructs the sub-objects of a small list menu and returns it. */
char *small_list_menu_construct_pal(UiSmallListMenu *self) {
    extern unsigned long long option_list_construct(void *);
    option_list_construct(&self->list);
    sprite_construct(&self->back);
    sprite_construct(&self->frame);
    return self;
}
