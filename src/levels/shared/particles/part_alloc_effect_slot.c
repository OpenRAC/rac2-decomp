/* KEPT: built with -frac2-gcse-unsplit-edges, which loads the high half of the table's address above the first branch,
   as in retail. */
#include "common.h"

typedef struct {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 flags; /* SLOT_IN_USE: it is taken */
    /* 0x20 */ u16 unk_20;
    /* 0x22 */ u16 unk_22;
    /* 0x24 */ u16 unk_24;
    /* 0x26 */ u16 unk_26;
    /* 0x28 */ u8 unk_28[8];
} LevelEffectSlot;

#define LEVEL_SLOT_COUNT 32
#define SLOT_IN_USE 5 /* what each of the two bits means is not known */

extern LevelEffectSlot g_screen_copy_regions_l00[];
extern int g_effect_slot_alloc_count MACRO_ADDR;

/* Takes a slot, the given one or with -1 the last free one, and fills it in. Returns its index, or -1 when none is
   free. */
int part_l00_alloc_effect_slot(int slot_index, u16 unk_20, u16 unk_22, u16 unk_24, u16 unk_26, int unk_14, int unk_10)
{
    LevelEffectSlot *slot;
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
    slot->unk_20 = unk_20;
    slot->unk_22 = unk_22;
    slot->unk_24 = unk_24;
    slot->unk_26 = unk_26;
    slot->unk_14 = unk_14;
    slot->flags = SLOT_IN_USE;
    slot->unk_10 = unk_10;
    return slot_index;
}
