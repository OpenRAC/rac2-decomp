#include "common.h"
#include "structs/ui_us2.h"
#include "game/math.h"


/* menu_set_word_4b8_us2, the USA v2.00 copy of choice_list_set_second_frame: the same C. */

extern unsigned long long option_list_construct(unsigned long long);


extern void option_list_set_rows(unsigned char *owner, float *records);

extern int option_list_get_selected(unsigned char *);

#ifndef RAC2_T_S_F49AFCBFE
#define RAC2_T_S_F49AFCBFE
#endif

/* Measured partial layouts; original type and game roles are unknown. */
/* hud_get_ring_icon_alpha: owner ABI/declaration review retained. */
/* The two menu labels at +0x2E8 and +0x330: shown according to the flags of the highlighted
   grid entry, and placed relative to the owner's position record. */
typedef struct { int x; int y; } MenuLabelOffset;
typedef struct { short a, b, c, id, e; } MenuGridEntry;
extern MenuGridEntry g_menu_item_table_first[];
extern MenuLabelOffset g_menu_grid_movie_label_offset;
extern void widget_set_visible(void *, int);

unsigned long long option_list_construct(unsigned long long value);

void option_list_set_rows(u8 *a0,f32 *a1);

/* Measured target: byte-identical across all 27 levels. */
/* Measured target: byte-identical across all 27 levels. */
/* Measured target: byte-identical across all 27 levels. */
s32 option_list_get_selected(u8 *a0);

/* Measured target: byte-identical across all 27 levels. */
/* Measured target: byte-identical across all 27 levels. */
void menu_set_word_4b8_us2(UiChoiceList *a0, s32 a1) { a0->shows_second_frame = a1; }

/* Measured target: byte-identical across all 27 levels. */
/* Forwards one shared global pointer plus a fixed byte offset, together with five distinct fixed offsets of the first object, into the same callee five times, reading one distinct word of the second object each call. */
/* stores the count in a field, then loops count times calling one helper on each successive 72-byte slot and passing the result to a second helper. */
/* Measured target: byte-identical across all 27 levels. */
/* Zeroes six word fields of an object, reads back the first one as a float, calls a helper twice with that float (then with 1.0f) over five float arguments, sets two more int fields, and calls a second helper with two float arguments. */
/* Measured target: byte-identical across all 27 levels. */
/* Measured target: byte-identical across all 27 levels. */
/* Store an indexed four-component parameter row and its float weight */
/* Measured target: byte-identical across all 27 levels. */
/* Initialises a record of four 1.0 floats, one zero, one small constant and four zero words, then runs the same four-argument setup four times with two selector flags swept over 0 and 1. */
/* Store four float components in a selected row of a parameter group */
/* Measured target: byte-identical across all 27 levels. */
/* Measured target: byte-identical across all 27 levels. */
/* Replace the value at offset 0x04 and, when it changes while the bound debug byte is zero, retain the previous value and set the two counters to 180 and 300; original game role is unknown. */
typedef struct { float values[3]; } StageFloatTable;
typedef struct { int values[3]; } StageIntTable;
extern const StageFloatTable g_item_grid_spacing_table, g_item_grid_result_table;
extern const StageIntTable g_item_grid_x_offsets, g_item_grid_y_offsets;
/* Stores an argument at +1012; if the word at +1024 is zero it returns, else it clears +1024, sets +12 to 1 and calls one callee four times on this+468/604/740/876 with argument 1. */

extern void widget_set_visible(void *, int);
/* Measured target: byte-identical across all 27 levels. */
