#include "common.h"
#include "game/gameplay.h"
extern s32 g_level_offer_entry_count __attribute__((sda));
extern u8 *g_level_object_list_l25[] __attribute__((nosda));

/* Offers every live entry to the handler that takes one pointer through the loop. */
void level_offer_entries_ptr_pal(u8 *entryArg) {
    s32 i;
    for (i = 0; i < g_level_offer_entry_count; i++) {
        entry_spawn_list_objects_with_flag(g_level_object_list_l25[i], entryArg);
    }
}
