#include "common.h"
#include "structs/ui_us2.h"
#include "game/hero.h"


/* Measured partial C views; original types and object ownership are unknown. */


/* Clears the state of the menu's list. */
void item_list_screen_reset_us2(UiItemListScreen *owner)
{
    item_list_reset(&owner->list);
}

/* Measured target: byte-identical across all 27 levels. */
/* Measured target: byte-identical across all 27 levels. */
