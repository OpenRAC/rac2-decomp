#include "common.h"
#include "structs/ui_kr.h"
#include "game/hero.h"

/* Returns the id of the entry selected in the menu's list. */
int item_list_screen_get_selected_l00_jp(UiItemListScreen *owner)
{
    return item_list_get_selected(&owner->list);
}
