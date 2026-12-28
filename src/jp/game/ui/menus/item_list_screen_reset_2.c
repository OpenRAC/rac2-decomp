#include "common.h"
#include "structs/ui_kr.h"
#include "game/hero.h"

/* Clears the state of the menu's list. */
void item_list_screen_reset_l00_jp(UiItemListScreen *owner)
{
    item_list_reset(&owner->list);
}
