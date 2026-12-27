#ifndef PVARS_SWINGSHOT_H
#define PVARS_SWINGSHOT_H

#include "common.h"
#include "structs/moby.h"

/*
 * Class 208 (MOBY_CLASS_SWINGSHOT).
 * Its update: swingshot_update.
 */

/* The hook does the same six steps for each of the three kinds of target. */
enum SwingshotState {
    SWINGSHOT_TAKE_OUT = 0,
    SWINGSHOT_READY = 1,
    /* pull the hero to a target */
    SWINGSHOT_GRAPPLE_FLY = 2,
    SWINGSHOT_GRAPPLE_HIT = 3,
    SWINGSHOT_GRAPPLE_TIGHTEN = 4, /* the rope stops waving */
    SWINGSHOT_GRAPPLE_HOLD = 5,
    SWINGSHOT_GRAPPLE_LET_GO = 6,
    SWINGSHOT_GRAPPLE_RETURN = 7,
    SWINGSHOT_PUT_AWAY = 8,
    /* swing under a target */
    SWINGSHOT_SWING_FLY = 9,
    SWINGSHOT_SWING_HIT = 10,
    SWINGSHOT_SWING_TIGHTEN = 11,
    SWINGSHOT_SWING_HOLD = 12,
    SWINGSHOT_SWING_LET_GO = 13,
    SWINGSHOT_SWING_RETURN = 14,
    /* pull a target to the hero */
    SWINGSHOT_PULL_FLY = 15,
    SWINGSHOT_PULL_HIT = 16,
    SWINGSHOT_PULL_TIGHTEN = 17,
    SWINGSHOT_PULL_HOLD = 18,
    SWINGSHOT_PULL_LET_GO = 19,
    SWINGSHOT_PULL_RETURN = 20,
    SWINGSHOT_IDLE = 21
};

typedef struct SwingshotVars {
    /* 0x00 */ u8 pad_00[0x14];
    /* 0x14 */ Moby *hook;
    /* 0x18 */ f32 wave_phase;
    /* 0x1C */ f32 unk_1C;
    /* 0x20 */ f32 wave_amplitude; /* how much the rope waves */
} SwingshotVars;

#endif /* PVARS_SWINGSHOT_H */
