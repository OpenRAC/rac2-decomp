#include "common.h"
#include "structs/ui_us2.h"


/* Measured partial C views; original types and object ownership are unknown. */


extern int item_list_get_selected(unsigned char *owner);


/* Returns the id of the entry selected in the menu's list. */
int item_list_screen_get_selected_us2(UiItemListScreen *owner)
{
    return item_list_get_selected(&owner->list);
}

/* Measured target: byte-identical across all 27 levels. */
/* Measured target: byte-identical across all 27 levels. */
/* func_00343638 is matched in 00343200-g8.c (-G8 small data). */
