#include "common.h"
#include "structs/ui_us2.h"
#include "structs/weapon_row.h"

/* func_US2_0033FF68, the USA v2.00 copy of func_0033F0A0: the same C, where swap locals *a *f. */



/* a slot of a ring of eight chosen items: 0x1C bytes, the item's label first and the item last */
typedef struct {
    unsigned int label;
    int state;
    char reserved08[16];
    int item;
} RecentSlot;


extern WeaponRow g_weapon_table[];
extern RecentSlot **g_radial_menu_pages[] __attribute__((sda));

/* Forwards one object pointer, eight pointer-plus-constant arguments and a null to ten calls in a fixed order. */
extern void *sprite_construct(void *);
extern char *label_construct(char *);
extern void *bar_construct(void *);
extern void *icon_construct(void *);
char *quick_select_screen_construct_us2(UiQuickSelectScreen *object)
{
    char *cursor;
    int i;
    UiLabel *cell_5;
    UiLabel *cell_1;
    UiLabel *cell_2;
    UiLabel *cell_3;
    UiLabel *cell_4;
    UiLabel *cell_6;
    UiIcon *cell_0;
    sprite_construct(&object->back);
    sprite_construct(&object->inner);
    sprite_construct(&object->backdrop);
    sprite_construct(&object->frame);
    sprite_construct(&object->border);
    sprite_construct(&object->panel);
    sprite_construct(&object->name_panel);
    sprite_construct(&object->cursor);
    bar_construct(&object->bar);
    sprite_construct(&object->ring_back);
    sprite_construct(&object->ring_frame);
    cursor = object->ring_slots;
    for (i = 7; i != -1; i--, cursor += 0x4C) sprite_construct(cursor);
    sprite_construct(&object->ring_cursor);
    cursor = object->ring_icons;
    i = 7;
    cell_5 = &object->first_arrow;
    cell_0 = &object->icon;
    cell_1 = &object->title;
    cell_6 = &object->second_arrow;
    cell_2 = &object->name_label;
    cell_3 = &object->left_hint;
    cell_4 = &object->right_hint;
    for (; i != -1; i--, cursor += 0x3C) icon_construct(cursor);
    icon_construct(cell_0);
    label_construct(cell_1);
    label_construct(cell_2);
    label_construct(cell_3);
    label_construct(cell_4);
    label_construct(cell_5);
    label_construct(cell_6);
    return object;
}

/* func_0033F218 is in 0033F030-radial-g8.c. */

/* Fills func_00337210's 23-word descriptor in the order of func_00344F98, with the child at
   o + 0x17C set up by func_00336390 just before f[10] takes it. */
typedef struct { unsigned int lo; unsigned int hi; } Word2;
extern const Word2 g_radial_info_left_word_pair_a;
extern const Word2 g_radial_info_left_word_pair_b;
extern const Word2 g_radial_info_left_word_pair_c;
extern const Word2 g_radial_info_shared_word_pair;
/* func_003407F8 follows the menu types below. */

/* a menu's table entry: ten bytes, the value a signed short at offset six */
typedef struct {
    char reserved00[6];
    short value;
    char reserved08[2];
} MenuEntry;

/* a menu's state: the selected entry's column and page, a flag and the entry's value */
typedef struct {
    char reserved00[0x814];
    int column;
    int page;
    int flag;
    int value;
} MenuState;

/* the table, in the memory a program replaces from 0x1A7C80 on: every program has
   its own copy of it at that address */
extern MenuEntry D_001FCE0[];
extern void quick_select_screen_add_item(MenuState *, MenuEntry *, int);
/* Puts the selected entry's item in the next slot of a ring of eight, first clearing a slot
   that already holds it, and calls func_002E5E58 with 4. An item that is 0, has no flag in
   D_001A7AF8 or whose definition's label is 0xEA7E only calls it with 5. Either way the ring
   index at 0x7CC moves on, wrapping after 7. The global's first read falls in a branch slot,
   where the assembler makes it $gp-relative; its other reads are absolute macro loads. */
void quick_select_screen_add_item(MenuState *self, MenuEntry *table, int columns);

/* Moves the selection of a menu's table: the buttons 0x1000 and 0x4000 move the page,
   0x8000 and 0x2000 the column and 0x40 asks for the entry's value, which is then kept
   in the state. The page moves compare against a variable, so that the compiler keeps
   the -1 in a register, as the retail code does. */
extern void *sprite_construct(void *);
extern char *label_construct(char *);
extern void *bar_construct(void *);
extern void *icon_construct(void *);
/* func_00340D68 is in 0033F030-grid-g8.c. */

/* Moves the selection of a menu grid and keeps the selected entry's value at
   0x214: the buttons 0x1000 and 0x4000 step the row (0x208, wrapping at the row
   count at 0x210), 0x8000 and 0x2000 the column (0x204, wrapping at 0x20C). A
   step down is stored, read back and stored again after the wrap test. */
/* initialises eight in-place sub-records of one object by four routines, then returns the object pointer */
/* stores three consecutive words; byte-identical across all 27 levels. */
/* Measured target: byte-identical across all 27 levels. */
/* func_00341610 is in 0033F030-g8.c (it reaches small data through $gp). */

