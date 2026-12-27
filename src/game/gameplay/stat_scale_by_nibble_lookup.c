#include "common.h"
#include "kill_counts.h"
/* scale_by_kill_count: the per-level table is a two-dimensional array (0x400 bytes a level) and
 * the level index an sda word, read with the lw macro as retail does.
 * Takes a three-bit field out of the byte at the given index (the high nibble's low three
 * bits for an odd index, the low three bits for an even one), looks that field up in a
 * table, and scales the byte found there: times the scale, over 100. */

extern u8 g_moby_kill_counts[][0x400];
extern int g_current_map_index __attribute__((sda));

/* Scales a reward by the percentage for how often this moby was already killed. */
int scale_by_kill_count(u8 *table, int scale, int index)
{
    int packed = g_moby_kill_counts[g_current_map_index][index >> 1];

    return (table[KILL_COUNT_IN(packed, index)] * scale) / 100;
}
