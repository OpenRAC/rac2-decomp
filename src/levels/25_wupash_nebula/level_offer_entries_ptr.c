#include "common.h"
#include "game/moby.h"
#include "game/gameplay.h"

/* The level's own live-object count lives in the small-data area; the list it walks
   is far larger than the eight-byte threshold, so it keeps absolute addressing. */
extern s32 g_level_offer_entry_count __attribute__((sda));

extern u8 *g_space_enemy_kinds_l25[] __attribute__((nosda));


/* Offers every live entry to the handler that takes one pointer through the loop. */
void level_offer_entries_ptr(u8 *entryArg) {
    s32 i;
    for (i = 0; i < g_level_offer_entry_count; i++) {
        space_spawn_enemy_group(g_space_enemy_kinds_l25[i], entryArg);
    }
}

/* Offers every live entry to the handler that carries one float through the loop. */
void level_offer_entries_float(u8 *entryArg, f32 extraValue) {
    s32 i;
    for (i = 0; i < g_level_offer_entry_count; i++) {
        moby_scatter_group_on_radius(g_space_enemy_kinds_l25[i], entryArg, extraValue);
    }
}


/* Offers every live entry to the handler that carries one float through the loop. */
void level_offer_entries_float_alt(u8 *entryArg, f32 extraValue) {
    s32 i;
    for (i = 0; i < g_level_offer_entry_count; i++) {
        moby_set_group_random_push(g_space_enemy_kinds_l25[i], entryArg, extraValue);
    }
}
