#include "common.h"
#include "structs/ui_us2.h"

/* menu_get_word_360_us2, the USA v2.00 copy of item_list_screen_get_extra_value: the same C. */


/* Measured partial C views; original types and object ownership are unknown. */


/* initialises eight in-place sub-records of one object by four routines, then returns the object pointer */
/* sda in this -G0 unit gives the one-instruction (macro) load of g_ui that retail has; a plain
   declaration splits it into lui/lw with two registers and shifts the register allocation */
extern void item_list_screen_set_title_mode(u8 *, u32);

/* constructor: stores the owner at +0x28C, allocates the 16-byte position at +0x288 and initialises the
   sub-objects at +0x0, +0x4C, +0x98, +0xE4, +0x1B0, +0x1F8, +0x240 and +0x298 */
/* Measured target: byte-identical across all 27 levels. */
/* Measured target: byte-identical across all 27 levels. */
s32 menu_get_word_360_us2(UiItemListScreen *a0) { return a0->extra_value; }

void item_list_screen_set_title_mode(u8 *a0, u32 a1);
