#include "common.h"
#include "moby_classes.h"
#include "structs/moby.h"
#include "structs/vector.h"


extern int g_tweak_item_ptrs[16];
extern int g_tweak_item_labels[16];
extern char g_tweak_item_types[16] MACRO_ADDR;

/* spawns object 0x118A at the owner's position, binds it to the owner and clears the three
   16-entry tables */
char *museum_tweak_menu_spawn(Moby *owner)
{
    Moby *menu = CreateMoby(MOBY_CLASS_MUSEUM_TWEAK_MENU);
    int i;

    if (menu != 0) {
        vec_copy(menu->position, owner->position);
        menu->parent = owner;
        menu->update_dist = 0xFF;
        for (i = 0; i < 16; i++) {
            g_tweak_item_ptrs[i] = 0;
            g_tweak_item_labels[i] = 0;
            g_tweak_item_types[i] = 0;
        }
    }
    return menu;
}
