/* KEPT: built with -frac2-gcse-unsplit-edges, which loads the high half of the table's address above the first branch,
   as in retail. */
#include "common.h"
#include "globals/screen_copy_regions.h"


#define LEVEL_SLOT_COUNT 32
#define SLOT_IN_USE 5 /* what each of the two bits means is not known */

extern ScreenCopyRegions g_screen_copy_regions_l00[];
extern int g_effect_slot_alloc_count MACRO_ADDR;

/* Takes a slot, the given one or with -1 the last free one, and fills it in. Returns its index, or -1 when none is
   free. */
int part_alloc_effect_slot_l00(int slot_index, u16 unk_20, u16 unk_22, u16 unk_24, u16 unk_26, int unk_14, void *unk_10)
{
    ScreenCopyRegions *slot;
    int i;

    if (slot_index < 0) {
        for (i = 0; i < LEVEL_SLOT_COUNT; i++) {
            if ((g_screen_copy_regions_l00[i].flags & SLOT_IN_USE) == 0) {
                slot_index = i;
            }
        }
        if (slot_index < 0) {
            return -1;
        }
    }
    slot = &g_screen_copy_regions_l00[slot_index];
    g_effect_slot_alloc_count++;
    slot->x = unk_20;
    slot->y = unk_22;
    slot->width = unk_24;
    slot->height = unk_26;
    slot->threshold = unk_14;
    slot->flags = SLOT_IN_USE;
    slot->result = unk_10;
    return slot_index;
}
