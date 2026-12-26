#include "common.h"
#include "globals/level_slot_entry.h"

extern LevelSlotEntry g_level_slot_table[];

/* Returns the main data of a slot if the slot belongs to this key, otherwise nothing. */
u8 *level_get_slot_body(int key, int index)
{
    if (g_level_slot_table[index].key != key)
        return 0;
    return g_level_slot_table[index].body;
}

/* Returns the header data of a slot if the slot belongs to this key, otherwise nothing. */
u8 *level_get_slot_header(int key, int index)
{
    if (g_level_slot_table[index].key != key)
        return 0;
    return g_level_slot_table[index].pad_008;
}
