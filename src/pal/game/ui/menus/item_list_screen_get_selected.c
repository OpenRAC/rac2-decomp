#include "common.h"
#include "structs/ui_pal.h"
#include "game/hero.h"

/* Measured partial C views; original types and object ownership are unknown. */

/* Returns the id of the entry selected in the menu's list. */
int item_list_screen_get_selected_pal(UiItemListScreen *owner)
{
    return item_list_get_selected(&owner->list);
}
