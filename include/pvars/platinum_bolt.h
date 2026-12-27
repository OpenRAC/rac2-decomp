#ifndef PVARS_PLATINUM_BOLT_H
#define PVARS_PLATINUM_BOLT_H

#include "common.h"

/* Moby.state */
enum PlatinumBoltState {
    PLATINUM_BOLT_WAITS = 1,
    PLATINUM_BOLT_IS_SHOWN = 2, /* the hero holds it up */
    PLATINUM_BOLT_WAITS_FOR_LANDING = 3 /* of the hero */
};

/*
 * Class 1134 (MOBY_CLASS_PLATINUM_BOLT).
 * Its update: platinum_bolt_update.
 */
typedef struct PlatinumBoltVars {
    /* 0x00 */ s32 bolt_index;
    /* 0x04 */ u8 pad_04[0x8];
    /* 0x0C */ s16 is_visible;
    /* 0x0E */ u8 pad_0E[0x2];
    /* 0x10 */ f32 base_position[4];
    /* 0x20 */ u8 pad_20[0x40];
    /* 0x60 */ f32 spin_x;
    /* 0x64 */ f32 spin_y;
    /* 0x68 */ f32 spin_z;
    /* 0x6C */ s32 glint_delay;
    /* 0x70 */ u8 pad_70[0x8];
    /* 0x78 */ s32 is_taken;
    /* 0x7C */ u8 pad_7C[0x4];
} PlatinumBoltVars;

typedef char PlatinumBoltVarsSizeCheck[(sizeof(PlatinumBoltVars) == 0x80) ? 1 : -1];

#endif /* PVARS_PLATINUM_BOLT_H */
