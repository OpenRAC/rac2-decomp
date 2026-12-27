#include "common.h"
#include "structs/moby.h"
#include "game/animation.h"


typedef struct {
    /* 0x00 */ u8 pad_00[0x24];
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ f32 unk_28;
    /* 0x2C */ f32 unk_2C;
} InitializeMobyAnimationBlendState;

/* Sets up an animation state from a source animation and optionally advances it right away. */
void initialize_moby_animation_blend(Moby *source, InitializeMobyAnimationBlendState *state, int valueA, int valueB, int frameCount, int advanceNow)
{
    ((u8 *)state)[0x22] = source->next_seq;
    ((u8 *)state)[0x20] = source->next_frame;
    ((u8 *)state)[0x23] = valueA;
    ((u8 *)state)[0x21] = valueB;
    state->unk_24 = 0;
    state->unk_28 = 1.0f;
    state->unk_2C = 1.0f / (float)frameCount;
    if (advanceNow != 0)
        AdvanceAndDecodeAnimationFrames(source, state);
}
