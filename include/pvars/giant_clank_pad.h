#ifndef PVARS_GIANT_CLANK_PAD_H
#define PVARS_GIANT_CLANK_PAD_H

#include "common.h"

/* Moby.state */
enum GiantClankPadState {
    GIANT_CLANK_PAD_WAITS = 1,
    GIANT_CLANK_PAD_STARTS_SCENE = 2,
    GIANT_CLANK_PAD_SHOWS_SCENE = 3,
    GIANT_CLANK_PAD_IS_USED = 4
};

/*
 * Class 3712 (MOBY_CLASS_GIANT_CLANK_PAD).
 * Its update: giant_clank_pad_update.
 */
typedef struct GiantClankPadVars {
    /* 0x00 */ s32 arena;
    /* 0x04 */ u8 pad_04[0x4];
    /* 0x08 */ s32 sound;
    /* 0x0C */ u8 pad_0C[0x4];
} GiantClankPadVars;

typedef char GiantClankPadVarsSizeCheck[(sizeof(GiantClankPadVars) == 0x10) ? 1 : -1];

#endif /* PVARS_GIANT_CLANK_PAD_H */
