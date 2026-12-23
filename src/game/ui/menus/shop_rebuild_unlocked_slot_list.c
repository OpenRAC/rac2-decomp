#include "include_asm.h"
#include "names.h"

/* Rebuilds the list of the slots after the current one that are unlocked (the bit in
   the save byte, or the fallback check), each with its id and table value. */

typedef struct {
    int value[5];
} Table;

typedef struct {
    int id;
    int value;
    int slot;
} Entry;

typedef struct {
    char pad[0x140];
    Entry entry[0x80];
    int count;
} List;

extern int g_shop_saved_bolts_level __attribute__((sda));
extern int g_shop_bolts_level_override __attribute__((sda));
extern Table g_shop_slot_value_table;
extern unsigned char g_game_flag_table[];
extern List g_vendor_menu_state;
extern int flag_is_byte_set(void);

/* Rebuilds the vendor's list of unlocked slots after the current one (up to slot 4). A slot
   counts when its bit in the save byte is set or the fallback flag check passes; each entry gets
   an id, a table value and the slot number. */
void shop_rebuild_unlocked_slot_list(void)
{
    Table slot_values = g_shop_slot_value_table;
    int i;

    g_vendor_menu_state.count = 0;
    g_shop_bolts_level_override = 0;
    for (i = g_shop_saved_bolts_level != 0 ? g_shop_saved_bolts_level + 1 : 1; i < 5; i++) {
        if ((unsigned int)i >= 8 ||
            ((g_game_flag_table[0x8D] >> i) & 1) == 0) {
            if (flag_is_byte_set() == 0)
                continue;
        }
        g_vendor_menu_state.entry[g_vendor_menu_state.count].slot = i;
        g_vendor_menu_state.entry[g_vendor_menu_state.count].value = slot_values.value[i];
        g_vendor_menu_state.entry[g_vendor_menu_state.count].id = i + 0xEA92;
        g_vendor_menu_state.count = g_vendor_menu_state.count + 1;
    }
}
