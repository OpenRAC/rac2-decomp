#ifndef PVARS_MINIROCKET_TUBE_H
#define PVARS_MINIROCKET_TUBE_H

#include "common.h"

/*
 * Class 1487 (MOBY_CLASS_MINIROCKET_TUBE).
 * Its update: minirocket_tube_update.
 */
typedef struct MinirocketTubeVars {
    /* 0x00 */ f32 cooldown;                /* seconds */
    /* 0x04 */ u8 pad_04[0xC];
    /* 0x10 */ struct Moby *target;
    /* 0x14 */ s32 lock_timer;
    /* 0x18 */ f32 lock_height;             /* how far above the target's position to aim */
    /* 0x1C */ s16 light;                   /* point light slot, -1: none */
    /* 0x1E */ s16 flash;                   /* frames of the muzzle flash that are left */
    /* 0x20 */ struct Moby *candidate;      /* the target that it is about to lock on to */
    /* 0x24 */ s32 candidate_timer;
    /* 0x28 */ s32 is_aiming;
    /* 0x2C */ s32 rumble_handle;           /* -1: none */
} MinirocketTubeVars;

#endif /* PVARS_MINIROCKET_TUBE_H */
