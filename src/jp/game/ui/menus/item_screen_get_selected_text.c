#include "common.h"
#include "structs/ui_kr.h"
#include "structs/weapon_row.h"
#include "enums/item_id.h"
#include "game/audio.h"
#include "game/particles.h"
#include "game/text.h"
#include "globals/grid_menu_cursor_cells.h"

extern unsigned char g_item_owned_flags[];
extern unsigned char g_has_commando_suit __attribute__((sda));
typedef struct { int v[4]; } Ids;
extern Ids g_grid_menu_text_ids;

/* Returns the text id of the selected grid entry: from the weapon table for owned items, from a fixed table for the small group, else 0. */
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
