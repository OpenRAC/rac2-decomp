#include "common.h"
#include "structs/ui_pal.h"
#include "structs/weapon_row.h"
#include "game/ui.h"
#include "game/particles.h"
#include "game/audio.h"
#include "game/gameplay.h"


extern char *sprite_construct_l00(u8 *);

extern char *icon_construct_l00(u8 *);

extern char *label_construct_l00(u8 *);

extern unsigned long long option_list_construct(u8 *);


/* Forwards one object pointer, eight pointer-plus-constant arguments and a null to ten calls in a fixed order. */

/* Sets words 20 and 21 of an item grid descriptor to their defaults, 0 and 1. */
static __inline__ void initDescriptor_340498(int *f) { f[20] = 0; f[21] = 1; }


/* quick_select_screen_add_item follows the menu types below. */


/* a menu's table entry: ten bytes, the value a signed short at offset six */
typedef struct {
    char reserved00[6];
    short value;
    char reserved08[2];
} MenuEntry;

/* a menu's state: the selected entry's column and page, a flag and the entry's value */

/* the table, in the memory a program replaces from 0x1A7C80 on: every program has
   its own copy of it at that address */

/* Moves the selection of a menu's table: the buttons 0x1000 and 0x4000 move the page,
   0x8000 and 0x2000 the column and 0x40 asks for the entry's value, which is then kept
   in the state. The page moves compare against a variable, so that the compiler keeps
   the -1 in a register, as the retail code does. */
/* Sets up the six parts of a small menu and returns it. */
u8 *small_grid_construct_pal(UiSmallGrid *self)
{
    sprite_construct(&self->frame);
    sprite_construct(&self->cursor);
    label_construct(&self->name_label);
    sprite_construct(&self->back);
    bar_construct(&self->bar);
    icon_construct(&self->icon);
    return self;
}

/* Moves the selection of a menu grid and keeps the selected entry's value at
   0x214: the buttons 0x1000 and 0x4000 step the row (0x208, wrapping at the row
   count at 0x210), 0x8000 and 0x2000 the column (0x204, wrapping at 0x20C). A
   step down is stored, read back and stored again after the wrap test. */
/* Lets the player move around a grid menu and remembers which entry is selected. */
int small_grid_update_pal(UiSmallGrid *self, unsigned int buttons, MenuEntry *table)
{
    float offset[2];
    memset(offset, 0, 8);
    if (table) {
        float *position;
        self->selected = 0;
        position = self->position;
        widget_set_position(&self->frame, offset[0] + position[0], offset[1] + position[1], 0.0f, 0.0f);
        if (buttons & 0x1000) {
            int n;
            snd_play_from_global_bank(3, 0, 0);
            self->row -= 1;
            n = self->row;
            if (n < 0) n = self->row_count - 1;
            self->row = n;
        } else if (buttons & 0x4000) {
            int n;
            snd_play_from_global_bank(3, 0, 0);
            n = self->row + 1;
            self->row = n < self->row_count ? n : 0;
        } else if (buttons & 0x8000) {
            int n;
            snd_play_from_global_bank(3, 0, 0);
            self->column -= 1;
            n = self->column;
            if (n < 0) n = self->column_count - 1;
            self->column = n;
        } else if (buttons & 0x2000) {
            int n;
            snd_play_from_global_bank(3, 0, 0);
            n = self->column + 1;
            self->column = n < self->column_count ? n : 0;
        }
        self->selected = table[self->column + self->row * self->column_count].value;
    }
    return 0;
}

/* initialises eight in-place sub-records of one object by four routines, then returns the object pointer */
/* Sets up the eight parts of a tabbed menu and returns it. */
u8 *tab_screen_construct_pal(UiTabScreen *self) {
    sprite_construct_l00(self);
    sprite_construct_l00(&self->frame);
    sprite_construct_l00(&self->inner);
    sprite_construct_l00(&self->border);
    sprite_construct_l00(&self->cursor);
    icon_construct_l00(&self->icon);
    label_construct_l00(&self->title);
    option_list_construct(&self->list);
    return self;
}


/* stores three consecutive words; byte-identical across all 27 levels. */
/* Stores the three entry tables used by the tabs of the menu. */
void tab_screen_set_tables_pal(UiTabScreen *self, s32 first, s32 second, s32 third) { *(s32 *)self->tab_rows = first; *(s32 *)&self->tab_rows[1] = second; *(s32 *)&self->tab_rows[2] = third; }

/* Measured target: byte-identical across all 27 levels. */
/* Turns the menu on or off by storing a flag. */
void tab_screen_set_enabled_pal(UiTabScreen *self, s32 value) { self->enabled = value; }
