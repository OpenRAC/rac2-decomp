#include "common.h"
#include "structs/ui_us2.h"

/* func_US2_00344458, the USA v2.00 copy of func_00343538: the same C. */


/* Measured partial C views; original types and object ownership are unknown. */

extern int item_list_fill(u8 *owner, const u8 *table);



/* initialises eight in-place sub-records of one object by four routines, then returns the object pointer */
/* sda in this -G0 unit gives the one-instruction (macro) load of D_001A8CFC that retail has; a plain
   declaration splits it into lui/lw with two registers and shifts the register allocation */
extern void item_list_screen_set_title_mode(u8 *, u32);

/* constructor: stores the owner at +0x28C, allocates the 16-byte position at +0x288 and initialises the
   sub-objects at +0x0, +0x4C, +0x98, +0xE4, +0x1B0, +0x1F8, +0x240 and +0x298 */
/* Fills the menu's list from an id table (USA v2.00 item_list_screen_fill). */
void item_list_screen_fill_us2(UiItemListScreen *menu, const u8 *table)
{
    item_list_fill(&menu->list, table);
}

/* Measured target: byte-identical across all 27 levels. */
/* Measured target: byte-identical across all 27 levels. */
void item_list_screen_set_title_mode(u8 *a0, u32 a1);

/* func_00343638 is matched in 00343200-g8.c (-G8 small data). */
