#include "common.h"
#include "game/hero.h"
#include "structs/ui.h"
/* item_list_screen_get_selected_l00_us2, the USA v2.00 copy of item_list_screen_get_selected_l00: the same C. */

void* list_page_construct_l00(void* param_1);

/* Initialize the owner subviews at 8 and 0x 2B 0, then return the supplied owner pointer. */
void* list_page_construct_l00(void* param_1);

/* Store the two scalar floating arguments through the supplied pointer cell; original game role is unknown. */
/* Returns the selected id of the list sub-object embedded in the owner. */
int item_list_screen_get_selected_l00_us2(UiItemListScreen *owner)
{
    return item_list_get_selected(&owner->list.ids[2]);
}

/* The fixed resident address load_forward_resident_address forwards. */
/* Returns the constant integer 1. Matches FUN_0012F940 disassembly and decompilation. */
