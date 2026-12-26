#include "common.h"
#include "structs/hud.h"
/* hud_find_entry_index: counts the 8-byte records of the table at 0x1B188C up to the one whose
 * first halfword is the given value or the 0xFFFF end; the end record is counted too
 * (retail increments in the delay slot of the end test). The table pointer is an sda
 * word, read with the lw macro, and both early exits share the one return. */

extern u16 *g_hud_element_table __attribute__((sda));


/* Finds the position of the entry with this id in the 8-byte entry table and returns it. */
/* rac1-decomp src/game/ui/hud.c: Hud_GetIconIndex() */
int hud_find_entry_index(int icon_id) {
    HudIcon *icons = g_hud_element_table;
    int i = 0;

    while (icons[i].id != HUD_NO_ICON && icons[i].id != icon_id) {
        i++;
    }
    return i;
}
