#include "common.h"
#include "game/save.h"
#include "game/moby.h"
#include "globals/unlock_entry_slots.h"

extern UnlockEntrySlots g_unlock_entry_slots[];
extern int g_unlock_text_ids[4] MACRO_ADDR;
extern int g_menu_object_flag MACRO_ADDR;

/* Unlock levels for the counts the player has collected. */
void menu_update_unlock_entries_us2(void)
{
    int reached_first = save_count_nonzero_flags() >= 15;
    int reached_second = save_count_nonzero_flags() >= 30;
    int reached_third = save_count_entries_above_threshold() >= 10;
    g_unlock_entry_slots[5].state = reached_first ? 3 : 2;
    g_unlock_entry_slots[6].state = reached_second ? 3 : 2;
    g_unlock_entry_slots[7].state = reached_third ? 10 : 2;
    g_unlock_entry_slots[8].state = reached_third ? 3 : 2;
    g_unlock_text_ids[0] = reached_first ? 0x2CB5 : 0x2CBB;
    g_unlock_text_ids[1] = reached_second ? 0x2CB6 : 0x2CBC;
    g_unlock_text_ids[2] = reached_third ? 0x2CB9 : 0x2CBD;
    g_unlock_text_ids[3] = reached_third ? 0x2CBA : 0x2CBD;
    if (g_menu_object_flag) g_unlock_entry_slots[8].id = 0;
}
