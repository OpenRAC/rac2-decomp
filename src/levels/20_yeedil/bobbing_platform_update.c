#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct YeedilBobbingPlatformVars {
    /* 0x00 */ u8 pad_00[0x70];
    /* 0x70 */ f32 unk_70;
    /* 0x74 */ f32 unk_74;
    /* 0x78 */ s32 unk_78;
    /* 0x7C */ s32 timer;
    /* 0x80 */ f32 unk_80;
} YeedilBobbingPlatformVars;

/* Built with -g as well as the grouped-copy profile: the line notes of -g give the nop pair
   retail has in front of the div.s. */
typedef int TI128 __attribute__((mode(TI)));

/* A vector of four floats, copied as one quadword. */
typedef union {
    TI128 q;
    float f[4];
} Vector;

extern int flag_set_first_pending(unsigned char *);

extern void moby_set_state(unsigned char *, int, int);

extern int fast_dec_word_timer(int *);

extern void FastVecSub(void *, const void *, const void *);

extern void mat_combine_and_store(void *, const void *, const void *, const void *);

/* Two-state mover. State 0 records the start position (object + 0x10) in state + 0x60 when
   func_002B3868 returns nonzero, and switches to state 1. State 1 steps the timer at
   state + 0x7C (set from state + 0x78 when func_002B3868 returns nonzero), restores the start
   position and adds to its height (object + 0x14) a value interpolated between the bounds at
   state + 0x74 and state + 0x70 by the timer phase, brought down to at most 1. Both states
   then pass the position change, the old rotation and the rotation at object + 0xF0 to
   func_002AD6F0. */
/* Moves a platform up and down in a repeating wave and passes its movement on to what rides on it. */
void bobbing_l20_platform_update(Moby *object) {
    Vector oldPosition, oldRotation, delta;
    YeedilBobbingPlatformVars *state = object->pvars;
    float phase, low, high, z;

    oldPosition.q = *(TI128 *)object->position;
    oldRotation.q = *(TI128 *)object->rot;
    switch (object->state) {
    case 0:
        if (flag_set_first_pending(object)) *(TI128 *)((unsigned char *)state + 0x60) = *(TI128 *)object->position;
        moby_set_state(object, 1, -1);
        break;
    case 1:
        if (flag_set_first_pending(object)) state->timer = state->unk_78;
        if (fast_dec_word_timer((int *)&state->timer)) moby_set_state(object, 1, -1);
        *(TI128 *)object->position = *(TI128 *)((unsigned char *)state + 0x60);
        phase = (float)state->timer / (float)state->unk_78 + state->unk_80;
        high = state->unk_70;
        low = state->unk_74;
        z = object->position[1];
        while (1.0f < phase) phase -= 1.0f;
        object->position[1] = z + (low + (high - low) * phase);
        break;
    }
    FastVecSub(&delta, object->position, &oldPosition);
    mat_combine_and_store((unsigned char *)state + 0x20, &delta, &oldRotation, object->rot);
}
