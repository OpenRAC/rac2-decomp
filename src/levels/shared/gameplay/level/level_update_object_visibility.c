#include "common.h"
#include "structs/moby.h"
#include "game/gameplay.h"

extern unsigned char *g_tie_table_l00 __attribute__((sda));
extern unsigned char *g_tie_table_end __attribute__((sda));
extern unsigned char *g_shrub_table __attribute__((sda));
extern unsigned char *g_shrub_table_end __attribute__((sda));
extern Moby *g_moby_pool_start_l00 __attribute__((sda));
extern Moby *g_moby_pool_end_l00 __attribute__((sda));

/* Shows or hides each object in three lists depending on whether it matches the selected item. */
void level_update_object_visibility(int selected)
{
    unsigned char *entry;
    for (entry = g_tie_table_l00; entry != g_tie_table_end; entry += 0x20) {
        if (level_find_first_accepted_entry(entry) != selected)
            entry[0x1E] |= 4;
        else
            entry[0x1E] &= 0xFB;
    }
    for (entry = g_shrub_table; entry != g_shrub_table_end; entry += 0x20) {
        if (level_find_first_accepted_entry(entry) != selected)
            entry[0x16] |= 1;
        else
            entry[0x16] &= 0xFE;
    }
    for (entry = g_moby_pool_start_l00; entry != g_moby_pool_end_l00; entry += 0x100) {
        if (((Moby *)entry)->oclass != MOBY_CLASS_RATCHET) {
            if (level_find_first_accepted_entry(entry + 0x10) != selected)
                ((Moby *)entry)->flags |= MOBY_HIDDEN_BY_SCENE;
            else
                ((Moby *)entry)->flags &= ~MOBY_HIDDEN_BY_SCENE;
        }
    }
}
