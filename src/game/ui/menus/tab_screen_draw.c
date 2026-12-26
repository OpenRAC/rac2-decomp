#include "common.h"
#include "structs/pad.h"
#include "structs/ui.h"
#include "game/particles.h"
#include "game/math.h"
#include "game/moby.h"
#include "game/text.h"

extern int option_list_get_selected(void *menu);
extern void option_list_set_position(struct UiOptionList *menu, float pos_x, float pos_y);
extern void *option_list_update(struct UiOptionList *menu, int buttons);
extern void *widget_get_colors(struct UiWidget *widget);


extern void tab_screen_draw_part(char *);

extern void tab_screen_draw_list(char *);

extern void tab_screen_draw_icons(char *);


extern void option_list_set_rows(unsigned char *owner, float *records);

void option_list_draw_rows(int);

void option_list_draw_rows(int param_1);

/* Reads a word at +544 of the object; returns when it is zero, otherwise calls a repeated callee four times with the object and the objects at +152, +76 and +228, then one callee each with +464, the object, the object and the object. */
/* Draws the tabbed menu when it is turned on. */
void tab_screen_draw(UiTabScreen *self)
{
    if (self->enabled == 0)
        return;
    sprite_draw(&self->back);
    sprite_draw(&self->inner);
    sprite_draw(&self->frame);
    sprite_draw(&self->border);
    label_draw(&self->title);
    tab_screen_draw_part(self);
    tab_screen_draw_list(self);
    tab_screen_draw_icons(self);
}

/* Sets up the three parts of a small list menu and returns it. */
char *small_list_menu_construct(UiSmallListMenu *self) {
    extern unsigned long long option_list_construct(void *);
    option_list_construct(&self->list);
    sprite_construct(&self->back);
    sprite_construct(&self->frame);
    return self;
}


/* Measured target: byte-identical across all 27 levels. */
/* Stores a value in the menu. */
void menu_set_value(UiSmallListMenu *self, s32 value) { self->enabled = value; }


/* Returns which entry of the list is selected. */
extern s32 small_list_menu_get_selected(char *);


/* Returns the index of the list's selected entry, read from the selector at +0x10. */
s32 small_list_menu_get_selected(char *object) {
    return option_list_get_selected(&((UiSmallListMenu *)object)->list);
}

/* Gives the list its table of entries. */
void small_list_menu_set_rows(UiSmallListMenu *owner, float *records)
{
    option_list_set_rows(&owner->list, records);
    owner->rows = records;
}


/* Sets the selected entry of the list and moves the list to the menu position. */
int small_list_menu_set_selected(UiSmallListMenu *object, int arg)
{
    UiOptionList *child = &object->list;
    option_list_update(child, arg);
    option_list_set_position(child, object->position[0], object->position[1]);
    return 0;
}


/* Sets up the parts of a list menu and returns it. */
char *list_menu_construct(UiListMenu *object) {
    extern unsigned long long option_list_construct(void *);
    sprite_construct(&object->back);
    sprite_construct(&object->frame);
    sprite_construct(&object->unk_098);
    sprite_construct(&object->cursor);
    icon_construct(&object->icon);
    option_list_construct(&object->list);
    return object;
}

/* Gives the list its table of entries. */
void list_menu_set_record_table(UiListMenu *owner, float *records)
{
    owner->rows = records;
    option_list_set_rows(&owner->list, records);
}

/* Measured target: byte-identical across all 27 levels. */
/* Turns the list on or off by storing a flag. */
void list_menu_set_enabled(UiListMenu *self, s32 value) { self->enabled = value; }

/* multiplies the index by 20 and adds it to a base; byte-identical across all 27 levels. */
/* Returns the address of the selected entry in the list table. */
s32 list_menu_get_selected_record(UiListMenu *self) { return (s32)self->rows + self->selected * 20; }


/* Does nothing. */
void list_menu_noop_hook(void)
{
}


/* Draws the selection cursor, playing a sound if a direction button was pressed. */
void list_menu_draw_cursor(char *object)
{
    int *slot;
    if (g_pad_state.pressed_unmasked & (PAD_UP | PAD_DOWN))
        math_ping_pong_blend_values(0, 0, 1, 0, 1);
    object += 0xE4;
    slot = widget_get_colors(object);
    *slot = math_ping_pong_blend_values(0x60442D00, 0x70FFFEED, 20, 0, 0);
    sprite_draw(object);
}

/* Draws the scrolling part of the list menu. */
void list_menu_draw_scroller(UiListMenu *object)
{
  option_list_draw_rows(&object->list);
  return;
}
