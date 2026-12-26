#include "common.h"
#include "pal_frames.h"
#include "pvars/keyed_group.h"
#include "structs/moby.h"
#include "game/moby.h"


static inline s16 RingEntry(s16 *ring, int i)
{
    return ring[i];
}

static inline int RingPending(s16 *ring, s16 index)
{
    s16 timer = RingEntry(ring, 10);
    s16 entry = RingEntry(ring, index);
    int limit = PAL_FRAMES(entry);
    return timer < limit;
}

/* ring_state_advance_pal, the PAL copy of AdvanceRingState: the same walk over the ring, where each
 * entry takes the 50 Hz scale. The scale makes the loop test too long for jump1 to copy in front of
 * the loop (more than 30 insns), so loop.c hoists first and the test is copied afterwards. */
void ring_state_advance_pal(Moby *moby)
{
    KeyedGroupVars *ring = moby->pvars;
    s16 ring_index = ring->key_index;
    while (RingPending(ring, ring_index)) {
        ring->key_index = (ring_index + 1) % 8;
        ring_index = ring->key_index;
    }
    if (((u16)ring->key_index & 1) == 0) {
        if (moby->state != 1)
            moby_set_state(moby, 1, -1);
    } else {
        if (moby->state != 2)
            moby_set_state(moby, 2, -1);
    }
}
