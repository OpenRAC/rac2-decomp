#include "common.h"
#include "structs/ui_pal.h"

extern void *sprite_construct(void *);
extern char *label_construct(char *);
extern void *bar_construct(void *);
extern void *icon_construct(void *);
extern void *sprite_construct(void *);
extern char *label_construct(char *);
extern void *bar_construct(void *);
extern void *icon_construct(void *);

/* Constructs the six widgets of the small menu and returns the menu pointer (PAL). */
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


typedef struct {
    char reserved00[6];
    short value;
    char reserved08[2];
} MenuEntry;
extern MenuEntry D_001FCE0[];
extern int snd_play_from_global_bank(int, unsigned int, void *);
extern void *memset(void *, int, unsigned int);
extern void widget_set_position(void *, float, float, float, float);

/* func_00340D68 is in 0033F030-grid-g8.c. */

/* Moves the selection of a menu grid and keeps the selected entry's value at
   0x214: the buttons 0x1000 and 0x4000 step the row (0x208, wrapping at the row
   count at 0x210), 0x8000 and 0x2000 the column (0x204, wrapping at 0x20C). A
   step down is stored, read back and stored again after the wrap test. */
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


extern char *func_L00_0042BAD0_6(u8 *);
extern char *func_L00_0042BFF8_5(u8 *);
extern char *func_L00_0042C290_6(u8 *);
extern unsigned long long func_00347EA0_1(u8 *);

/* initialises eight in-place sub-records of one object by four routines, then returns the object pointer */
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
/* Stores the three record tables of the tab menu (PAL). */
void tab_screen_set_tables_pal(UiTabScreen *self, s32 table_a, s32 table_b, s32 table_c) { *(s32 *)self->tab_rows = table_a; *(s32 *)&self->tab_rows[1] = table_b; *(s32 *)&self->tab_rows[2] = table_c; }

/* Measured target: byte-identical across all 27 levels. */
/* Sets whether the tab menu is enabled (PAL). */
void tab_screen_set_enabled_pal(UiTabScreen *self, s32 enabled) { self->enabled = enabled; }

