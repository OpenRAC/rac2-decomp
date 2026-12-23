#include "include_asm.h"
#include "names.h"

typedef unsigned char u8;

typedef signed int s32;

typedef float f32;

/* The level's own live-object count lives in the small-data area; the list it walks
   is far larger than the eight-byte threshold, so it keeps absolute addressing. */
extern s32 g_level_offer_entry_count __attribute__((sda));

extern u8 *g_level_entry_lists[] __attribute__((nosda));

extern void entry_spawn_list_objects_with_flag(void *, void *);

extern void moby_scatter_group_on_radius(void *, void *, f32);

/* func_L05_0037D608 is matched in its own unit, src/levels/shared/moby/groups/moby_set_group_random_push.c (default flags). */

/* Offers every live entry to the handler that takes one pointer through the loop. */
void level_offer_entries_ptr(u8 *entryArg) {
    s32 i;
    for (i = 0; i < g_level_offer_entry_count; i++) {
        entry_spawn_list_objects_with_flag(g_level_entry_lists[i], entryArg);
    }
}

/* Offers every live entry to the handler that carries one float through the loop. */
void level_offer_entries_float(u8 *entryArg, f32 extraValue) {
    s32 i;
    for (i = 0; i < g_level_offer_entry_count; i++) {
        moby_scatter_group_on_radius(g_level_entry_lists[i], entryArg, extraValue);
    }
}

extern void moby_set_group_random_push(void *, void *, f32);

/* Offers every live entry to the handler that carries one float through the loop. */
void level_offer_entries_float_alt(u8 *entryArg, f32 extraValue) {
    s32 i;
    for (i = 0; i < g_level_offer_entry_count; i++) {
        moby_set_group_random_push(g_level_entry_lists[i], entryArg, extraValue);
    }
}
