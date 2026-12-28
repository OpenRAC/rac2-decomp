#include "common.h"
#include "enums/text_id.h"
#include "structs/ui.h"
#include "structs/weapon_row.h"
#include "enums/item_id.h"
#include "game/hero.h"
#include "game/audio.h"
#include "game/particles.h"
#include "game/text.h"
#include "globals/grid_menu_cursor_cells.h"

/* Per-mode lookup of the selected entry's id (the short at +0x42 of a 0xE0-byte record).
   Retail reads the mode 1 flag byte through a bare small-data symbol, so it is declared sda
   under its own name (g_has_commando_suit, the byte at +6 of the g_item_owned_flags flags) in this -G0 file. */
extern unsigned char g_item_owned_flags[];
extern unsigned char g_has_commando_suit __attribute__((sda));
/* The four text ids, copied from their retail data: the build keeps no compiler .rodata. */
typedef struct { int v[4]; } Ids;
extern Ids g_grid_menu_text_ids;

/* Returns the text id of the entry the cursor is on, or 0 if it cannot be picked. */
int item_screen_get_selected_text_jp(UiItemScreen *state)
{
    Ids table = g_grid_menu_text_ids;
    int value;

    switch (state->group) {
    case 0:
    case 2: {
        int index = state->selected;
        if (g_item_owned_flags[index] != 0) {
            value = (short)g_weapon_table[g_item_slot_to_record[index]].vendor_text;
            break;
        }
        return 0;
    }
    case 1:
        if (g_has_commando_suit != 0) {
            value = (short)g_weapon_table[g_item_slot_to_record[ITEM_COMMANDO_SUIT]].vendor_text;
            break;
        }
        return 0;
    case 3:
        value = table.v[state->selected];
        break;
    default:
        value = 0;
        break;
    }
    return value;
}
