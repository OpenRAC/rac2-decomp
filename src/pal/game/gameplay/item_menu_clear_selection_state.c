#include "common.h"
#include "structs/ui_pal.h"


/* Measured partial C views; original types and object ownership are unknown. */


extern void item_list_reset(unsigned char *owner);


/* Clears the state of the menu's list. */
void item_list_screen_reset_pal(UiItemListScreen *owner)
{
    item_list_reset(&owner->list);
}

/* Measured target: byte-identical across all 27 levels. */
/* Measured target: byte-identical across all 27 levels. */
/* func_00343638 is matched in 00343200-g8.c (-G8 small data). */
