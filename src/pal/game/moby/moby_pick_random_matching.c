#include "common.h"
#include "structs/weapon_row.h"
#include "structs/moby.h"

typedef struct {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 out_e;
    /* 0x1C */ f32 out_f;
} MobyPickRandomMatchingEntry;

/* Picks one at random of the entries whose first byte matches, and returns its scaled values (PAL). */
int moby_pick_random_matching_pal(Moby *owner, int kind, int *outIndex,
                                       float *outA, float *outB, float *outC, float *outD,
                                       float *outE, float *outF, float *outG)
{
    int matches;
    int count;
    int i;
    int pick;
    int remaining;
    u8 *entry;

    matches = 0;
    count = owner->pclass->seq_count;
    if (count != 0) {
        int *slot = (int *)(owner->pclass->seqs);
        u8 *info;
        remaining = count;
        do {
            info = *(u8 **)(*slot + 20);
            if (info != 0 && *info == kind)
                matches++;
            slot++;
            remaining--;
        } while (remaining != 0);
    }

    if (matches != 0)
        goto second;

    return 0;

found:
    *outA = ((MobyPickRandomMatchingEntry *)entry)->unk_08 * 0.020000001f;
    *outB = ((MobyPickRandomMatchingEntry *)entry)->unk_0C * 0.020000001f;
    *outC = ((MobyPickRandomMatchingEntry *)entry)->unk_10 * 0.00040000002f;
    *outD = ((MobyPickRandomMatchingEntry *)entry)->unk_14 * 0.00040000002f;
    *outG = ((MobyPickRandomMatchingEntry *)entry)->unk_04 * 0.00040000002f;
    *outE = ((MobyPickRandomMatchingEntry *)entry)->out_e;
    *outF = ((MobyPickRandomMatchingEntry *)entry)->out_f;
    *outIndex = i;
    return 1;

second:
    pick = math_random_int_below(matches);
    for (i = 0; i < owner->pclass->seq_count; i++) {
        char *table = (char *)(owner->pclass->seqs);
        char *slotEntry = *(char **)(table + i * 4);
        entry = *(u8 **)(slotEntry + 0x14);
        if (entry == 0 || *entry != kind)
            continue;
        if (pick == 0)
            goto found;
        pick--;
    }
    return 0;
}
