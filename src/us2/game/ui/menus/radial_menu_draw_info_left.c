#include "common.h"
#include "structs/ui_us2.h"
#include "structs/weapon_row.h"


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

/* Sets words 20 and 21 of an item grid descriptor to their defaults, 0 and 1. */
static __inline__ void initDescriptor_340498(int *f) { f[20] = 0; f[21] = 1; }

/* Draws the item description panel on the left side of the radial menu. */
void quick_select_screen_draw_weapon_grid_us2(UiQuickSelectScreen *menu)
{
    Word2 q0 = g_radial_info_left_word_pair_a;
    Word2 q1 = g_radial_info_left_word_pair_b;
    Word2 q2 = g_radial_info_left_word_pair_a;
    Word2 q3 = g_radial_info_left_word_pair_c;
    Word2 q4 = g_radial_info_shared_word_pair;
    int descriptor[23];
    UiSprite *title_widget;

    initDescriptor_340498(descriptor);
    descriptor[19] = menu->in_ring;
    descriptor[21] = menu->selected == 0;
    descriptor[3] = menu->column;
    descriptor[4] = menu->row;
    descriptor[16] = (int)menu->name;
    descriptor[9] = (int)&q4;
    descriptor[1] = 4;
    descriptor[2] = 6;
    descriptor[0] = (int)g_menu_item_table_first;
    descriptor[17] = (int)&menu->name_label;
    descriptor[13] = (int)&menu->bar;
    descriptor[14] = 0;
    title_widget = &menu->panel;
    sprite_set_image(title_widget, g_ui->images, 0x23);
    descriptor[10] = (int)title_widget;
    descriptor[12] = (int)&menu->cursor;
    descriptor[11] = (int)&menu->backdrop;
    descriptor[15] = (int)&menu->icon;
    descriptor[18] = (int)menu->position;
    descriptor[8] = (int)&q3;
    descriptor[7] = (int)&q2;
    descriptor[6] = (int)&q1;
    descriptor[5] = (int)&q0;
    descriptor[22] = 0;
    DrawItemGrid(descriptor);
}


/* func_003407F8 follows the menu types below. */


/* a menu's state: the selected entry's column and page, a flag and the entry's value */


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


