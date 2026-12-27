#include "common.h"
#include "enums/progress_flag.h"
#include "game/gameplay.h"
#include "structs/vendor.h"

/* Rebuilds the list of the slots after the current one that are unlocked (the bit in
   the save byte, or the fallback check), each with its id and table value. */

typedef struct {
    int value[5];
} ShopRebuildUnlockedTable;

extern int g_shop_saved_bolts_level __attribute__((sda));
extern int g_shop_bolts_level_override __attribute__((sda));
extern ShopRebuildUnlockedTable g_shop_slot_value_table;
extern unsigned char g_game_flag_table[];
extern VendorState g_vendor_menu_state;

/* Rebuilds the vendor's list of unlocked slots after the current one (up to slot 4). A slot
   counts when its bit in the save byte is set or the fallback flag check passes; each entry gets
   an id, a table value and the slot number. */
void shop_rebuild_unlocked_slot_list(void)
{
    ShopRebuildUnlockedTable slot_values = g_shop_slot_value_table;
    int i;

    g_vendor_menu_state.row_count = 0;
    g_shop_bolts_level_override = 0;
    for (i = g_shop_saved_bolts_level != 0 ? g_shop_saved_bolts_level + 1 : 1; i < 5; i++) {
        if ((unsigned int)i >= 8 ||
            ((g_game_flag_table[PROGRESS_ARMOR_BOUGHT] >> i) & 1) == 0) {
            if (is_challenge_mode() == 0)
                continue;
        }
        g_vendor_menu_state.rows.armor[g_vendor_menu_state.row_count].armor = i;
        g_vendor_menu_state.rows.armor[g_vendor_menu_state.row_count].price = slot_values.value[i];
        g_vendor_menu_state.rows.armor[g_vendor_menu_state.row_count].text = i + 0xEA92;
        g_vendor_menu_state.row_count = g_vendor_menu_state.row_count + 1;
    }
}
