#include "common.h"
#include "structs/ui_us2.h"
#include "structs/weapon_row.h"

/* func_US2_003413A8, the USA v2.00 copy of func_00340498: the same C. */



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
/* func_0033F218 is in 0033F030-radial-g8.c. */

/* Fills func_00337210's 23-word descriptor in the order of func_00344F98, with the child at
   o + 0x17C set up by func_00336390 just before f[10] takes it. */
typedef struct { unsigned int lo; unsigned int hi; } Word2;
extern const Word2 g_radial_info_left_word_pair_a;
extern const Word2 g_radial_info_left_word_pair_b;
extern const Word2 g_radial_info_left_word_pair_c;
extern const Word2 g_radial_info_shared_word_pair;
extern char g_menu_item_table_first[];
extern UiState *g_ui __attribute__((sda));
extern void sprite_set_image(void *, void *, int);
extern void DrawItemGrid(int *);

static __inline__ void initDescriptor_340498(int *desc) { desc[20] = 0; desc[21] = 1; }

/* Draws the left info grid of the radial menu (USA v2.00 layout). */
void quick_select_screen_draw_weapon_grid_us2(UiQuickSelectScreen *menu)
{
    Word2 q0 = g_radial_info_left_word_pair_a;
    Word2 q1 = g_radial_info_left_word_pair_b;
    Word2 q2 = g_radial_info_left_word_pair_a;
    Word2 q3 = g_radial_info_left_word_pair_c;
    Word2 q4 = g_radial_info_shared_word_pair;
    int desc[23];
    UiSprite *child;

    initDescriptor_340498(desc);
    desc[19] = menu->in_ring;
    desc[21] = menu->selected == 0;
    desc[3] = menu->column;
    desc[4] = menu->row;
    desc[16] = (int)menu->name;
    desc[9] = (int)&q4;
    desc[1] = 4;
    desc[2] = 6;
    desc[0] = (int)g_menu_item_table_first;
    desc[17] = (int)&menu->name_label;
    desc[13] = (int)&menu->bar;
    desc[14] = 0;
    child = &menu->panel;
    sprite_set_image(child, g_ui->images, 0x23);
    desc[10] = (int)child;
    desc[12] = (int)&menu->cursor;
    desc[11] = (int)&menu->backdrop;
    desc[15] = (int)&menu->icon;
    desc[18] = (int)menu->position;
    desc[8] = (int)&q3;
    desc[7] = (int)&q2;
    desc[6] = (int)&q1;
    desc[5] = (int)&q0;
    desc[22] = 0;
    DrawItemGrid(desc);
}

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

