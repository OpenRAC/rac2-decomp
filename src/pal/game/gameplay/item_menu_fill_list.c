#include "common.h"
#include "structs/ui_pal.h"


/* Measured partial C views; original types and object ownership are unknown. */

extern int item_list_fill(u8 *owner, const u8 *table);


/* Fills the menu's item list from a table of entries. */
void item_list_screen_fill_pal(UiItemListScreen *menu, const u8 *table)
{
    item_list_fill(&menu->list, table);
}


/* Measured target: byte-identical across all 27 levels. */
/* Measured target: byte-identical across all 27 levels. */
/* func_00343638 is matched in 00343200-g8.c (-G8 small data). */
