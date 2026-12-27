#include "common.h"
#include "structs/vector.h"
#include "structs/ui_us2.h"
#include "game/math.h"
#include "globals/menu_item_table_first.h"

/* menu_get_word_60_us2, the USA v2.00 copy of option_list_get_selected: the same C. */

extern unsigned long long option_list_construct(unsigned long long);

extern void option_list_set_rows(unsigned char *owner, float *records);

extern int menu_get_word_60_us2(unsigned char *);

/* The two menu labels at +0x2E8 and +0x330: shown according to the flags of the highlighted
   grid entry, and placed relative to the owner's position record. */

unsigned long long option_list_construct(unsigned long long value);

void option_list_set_rows(u8 *a0,f32 *a1);

s32 menu_get_word_60_us2(u8 *a0) { return ((UiOptionList *)a0)->selected; }

/* Replace the value at offset 0x04 and, when it changes while the bound debug byte is zero, retain the previous value and set the two counters to 180 and 300; original game role is unknown. */
typedef struct { float values[3]; } StageFloatTable;
typedef struct { int values[3]; } StageIntTable;
extern const StageFloatTable g_item_grid_spacing_table, g_item_grid_result_table;
extern const StageIntTable g_item_grid_x_offsets, g_item_grid_y_offsets;
