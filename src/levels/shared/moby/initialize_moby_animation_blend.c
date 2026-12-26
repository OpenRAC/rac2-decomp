#include "common.h"
#include "structs/moby.h"

extern void AdvanceAndDecodeAnimationFrames(unsigned char *, unsigned char *);

/* Sets up an animation state from a source animation and optionally advances it right away. */
void initialize_moby_animation_blend(Moby *source, unsigned char *state, int valueA, int valueB, int frameCount, int advanceNow)
{
    state[0x22] = source->next_seq;
    state[0x20] = source->next_frame;
    state[0x23] = valueA;
    state[0x21] = valueB;
    *(int *)(state + 0x24) = 0;
    *(float *)(state + 0x28) = 1.0f;
    *(float *)(state + 0x2C) = 1.0f / (float)frameCount;
    if (advanceNow != 0)
        AdvanceAndDecodeAnimationFrames(source, state);
}
