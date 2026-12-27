#include "common.h"
#include "structs/weapon_row.h"
#include "structs/moby.h"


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
    *outA = *(float *)(entry + 8) * 0.020000001f;
    *outB = *(float *)(entry + 0xC) * 0.020000001f;
    *outC = *(float *)(entry + 0x10) * 0.00040000002f;
    *outD = *(float *)(entry + 0x14) * 0.00040000002f;
    *outG = *(float *)(entry + 4) * 0.00040000002f;
    *outE = *(float *)(entry + 0x18);
    *outF = *(float *)(entry + 0x1C);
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
