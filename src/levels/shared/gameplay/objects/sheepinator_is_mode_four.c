#include "common.h"
#include "globals/sheepinator_slot_entry.h"

extern SheepinatorSlotEntry g_sheepinator_slot_table[];

extern unsigned int g_sheepinator_record_count __attribute__((sda));

/* True when the shared mode word equals four. */
int sheepinator_is_mode_four(void)
{
    return (g_sheepinator_record_count ^ 4) == 0;
}

/* Clears the first word of five consecutive 16-byte records, from the last one down, then the mode word. */
void sheepinator_clear_records(void)
{
    int i;

    for (i = 4; i >= 0; i--)
        g_sheepinator_slot_table[i].unk_000 = 0;

    g_sheepinator_record_count = 0;
}
