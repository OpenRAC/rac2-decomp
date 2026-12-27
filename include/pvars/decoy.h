#ifndef PVARS_DECOY_H
#define PVARS_DECOY_H

#include "common.h"

struct Moby;

/* Moby.state */
enum DecoyState {
    DECOY_IS_THROWN = 1,
    DECOY_LANDS = 2,
    DECOY_STANDS = 3,
    DECOY_SHRINKS = 4,
    DECOY_STARTS_TO_SHRINK = 5,
    DECOY_IS_GONE = 6
};

/*
 * Class 203 (MOBY_CLASS_DECOY).
 * Its update: decoy_update.
 */
typedef struct DecoyVars {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ s16 unk_02;
    /* 0x04 */ u8 unk_04;
    /* 0x05 */ u8 unk_05;
    /* 0x06 */ u8 unk_06;
    /* 0x07 */ u8 unk_07;
    /* 0x08 */ u8 unk_08;
    /* 0x09 */ u8 unk_09;
    /* 0x0A */ u8 pad_0A[0x2];
    /* 0x0C */ s16 unk_0C;
    /* 0x0E */ s16 unk_0E;
    /* 0x10 */ f32 destination[4];
    /* 0x20 */ s32 effect_slot;
    /* 0x24 */ f32 hits_left;
    /* 0x28 */ s32 timer_28;
    /* 0x2C */ s32 timer_2C;
    /* 0x30 */ s32 is_shocked;
    /* 0x34 */ struct Moby *last_attacker;
    /* 0x38 */ struct Moby *parent;
    /* 0x3C */ s32 frames;
    /* 0x40 */ s32 is_listed;
    /* 0x44 */ s32 is_dying;
    /* 0x48 */ f32 side_distance;
    /* 0x4C */ f32 speed;
} DecoyVars;

#endif /* PVARS_DECOY_H */
