#ifndef PVARS_MOVING_BEAM_H
#define PVARS_MOVING_BEAM_H

#include "common.h"

/*
 * Class 1494.
 * Its update: moving_beam_update.
 */
typedef struct MovingBeamVars {
    /* 0x00 */ f32 beam_start[4];
    /* 0x10 */ s16 timer;
    /* 0x12 */ s16 owner_is_hero;
    /* 0x14 */ u8 pad_14[0x4];
    /* 0x18 */ s16 index;
    /* 0x1A */ s16 weapon_slot;
    /* 0x1C */ u8 pad_1C[0x4];
    /* 0x20 */ f32 velocity[4];
    /* 0x30 */ f32 position[4];
    /* 0x40 */ u8 pad_40[0xA];
    /* 0x4A */ s16 unk_4A;
    /* 0x4E */ u8 pad_4E[0x2E];
    /* 0x7C */ s32 unk_7C;
} MovingBeamVars;

#endif /* PVARS_MOVING_BEAM_H */
