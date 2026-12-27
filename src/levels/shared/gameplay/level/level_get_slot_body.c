#include "common.h"
#include "globals/level_slot_entry.h"

extern LevelSlotEntry g_effect_record_table_2_l00[];

/* Returns the main data of a slot if the slot belongs to this key, otherwise nothing. */
u8 *level_get_slot_body(int key, int index)
{
    if (g_effect_record_table_2_l00[index].key != key)
        return 0;
    return g_effect_record_table_2_l00[index].body;
}

/* Returns the header data of a slot if the slot belongs to this key, otherwise nothing. */
u8 *level_get_slot_header(int key, int index)
{
    if (g_effect_record_table_2_l00[index].key != key)
        return 0;
    return g_effect_record_table_2_l00[index].pad_008;
}
