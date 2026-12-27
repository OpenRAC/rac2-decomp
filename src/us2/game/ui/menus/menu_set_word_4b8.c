#include "common.h"
#include "structs/vector.h"
#include "structs/ui_us2.h"
#include "game/math.h"
#include "globals/menu_item_table_first.h"

/* menu_set_word_4b8_us2, the USA v2.00 copy of choice_list_set_second_frame: the same C. */

extern unsigned long long option_list_construct(unsigned long long);

extern void option_list_set_rows(unsigned char *owner, float *records);

extern int option_list_get_selected(unsigned char *);

/* The two menu labels at +0x2E8 and +0x330: shown according to the flags of the highlighted
   grid entry, and placed relative to the owner's position record. */

extern void widget_set_visible(void *, int);

unsigned long long option_list_construct(unsigned long long value);

void option_list_set_rows(u8 *a0,f32 *a1);

s32 option_list_get_selected(u8 *a0);

void menu_set_word_4b8_us2(UiChoiceList *a0, s32 a1) { a0->shows_second_frame = a1; }

/* Replace the value at offset 0x04 and, when it changes while the bound debug byte is zero, retain the previous value and set the two counters to 180 and 300; original game role is unknown. */
typedef struct { float values[3]; } StageFloatTable;
typedef struct { int values[3]; } StageIntTable;
extern const StageFloatTable g_item_grid_spacing_table, g_item_grid_result_table;
extern const StageIntTable g_item_grid_x_offsets, g_item_grid_y_offsets;
/* Stores an argument at +1012; if the word at +1024 is zero it returns, else it clears +1024, sets +12 to 1 and calls one callee four times on this+468/604/740/876 with argument 1. */

extern void widget_set_visible(void *, int);
