#include "common.h"
#include "globals/map_overlay_state.h"
/* Carried from rac3-decomp (src/levels/shared/L01_0042DB28.c, func_L01_0042E1D8): the
   same instructions with rac2's offsets. Returns map_find_free_slot(1) when it is non-zero;
   otherwise picks the first of slots 1-4 whose flags lack 0x1000 and whose word is set
   (5 when none is), hands it to map_move_cache_slot(0, slot) and returns it. */


typedef struct {
    u8 pad[0x288];
    s32 buffers[5];
    s32 map_ids[5];
} SlotBlock;

extern MapOverlayState g_map_overlay_state;
extern s32 map_find_free_slot(s32);
extern void map_move_cache_slot(s32, s32);

/* Picks a map cache slot to load into, avoiding slot 0: returns the free slot found by searching
   from the top, or -1. When that is slot 0, moves the first of slots 1 to 4 that has a buffer
   and a map id without bit 0x1000 into slot 0, and returns the slot it vacated (5 if none
   qualifies). */
s32 map_select_first_usable_slot(void) {
    s32 slot = map_find_free_slot(1);

    if (slot != 0) {
        return slot;
    }
    for (slot = 1; slot < 5; slot++) {
        if (!(g_map_overlay_state.flags[slot] & 0x1000) && ((SlotBlock *)&g_map_overlay_state)->buffers[slot] != 0) {
            break;
        }
    }
    map_move_cache_slot(0, slot);
    return slot;
}
