#include "common.h"
#include "structs/ui_pal.h"
#include "structs/weapon_row.h"


extern char *func_L00_0042BAD0_6(u8 *);

extern char *func_L00_0042BFF8_5(u8 *);

extern char *func_L00_0042C290_6(u8 *);

extern unsigned long long func_00347EA0_1(u8 *);


/* Forwards one object pointer, eight pointer-plus-constant arguments and a null to ten calls in a fixed order. */
extern void *sprite_construct(void *);
extern char *label_construct(char *);
extern void *bar_construct(void *);
extern void *icon_construct(void *);
/* func_0033F218 is in 0033F030-radial-g8.c. */


/* Sets words 20 and 21 of an item grid descriptor to their defaults, 0 and 1. */
static __inline__ void initDescriptor_340498(int *f) { f[20] = 0; f[21] = 1; }


/* func_003407F8 follows the menu types below. */


/* a menu's table entry: ten bytes, the value a signed short at offset six */
typedef struct {
    char reserved00[6];
    short value;
    char reserved08[2];
} MenuEntry;

/* a menu's state: the selected entry's column and page, a flag and the entry's value */

/* the table, in the memory a program replaces from 0x1A7C80 on: every program has
   its own copy of it at that address */
extern int snd_play_from_global_bank(int, unsigned int, void *);
extern void *memset(void *, int, unsigned int);
extern void widget_set_position(void *, float, float, float, float);

/* Moves the selection of a menu's table: the buttons 0x1000 and 0x4000 move the page,
   0x8000 and 0x2000 the column and 0x40 asks for the entry's value, which is then kept
   in the state. The page moves compare against a variable, so that the compiler keeps
   the -1 in a register, as the retail code does. */
extern void *sprite_construct(void *);
extern char *label_construct(char *);
extern void *bar_construct(void *);
extern void *icon_construct(void *);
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

/* func_00340D68 is in 0033F030-grid-g8.c. */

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
    func_L00_0042BAD0_6(self);
    func_L00_0042BAD0_6(&self->frame);
    func_L00_0042BAD0_6(&self->inner);
    func_L00_0042BAD0_6(&self->border);
    func_L00_0042BAD0_6(&self->cursor);
    func_L00_0042BFF8_5(&self->icon);
    func_L00_0042C290_6(&self->title);
    func_00347EA0_1(&self->list);
    return self;
}


/* stores three consecutive words; byte-identical across all 27 levels. */
/* Stores the three entry tables used by the tabs of the menu. */
void tab_screen_set_tables_pal(UiTabScreen *self, s32 first, s32 second, s32 third) { *(s32 *)self->tab_rows = first; *(s32 *)&self->tab_rows[1] = second; *(s32 *)&self->tab_rows[2] = third; }

/* Measured target: byte-identical across all 27 levels. */
/* Turns the menu on or off by storing a flag. */
void tab_screen_set_enabled_pal(UiTabScreen *self, s32 value) { self->enabled = value; }


/* func_00341610 is in 0033F030-g8.c (it reaches small data through $gp). */


