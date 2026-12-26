#ifndef PVARS_JOBA_BEAM_SHOT_H
#define PVARS_JOBA_BEAM_SHOT_H

#include "common.h"
#include "structs/moby.h"

struct Moby;

/*
 * Class 3629.
 * Its update: beam_shot_update.
 */
typedef struct JobaBeamShotVars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ f32 beam_start[4];
    /* 0x20 */ f32 beam_end[4];
    /* 0x30 */ f32 angle;
    /* 0x34 */ u8 pad_34[0xC];
    /* 0x40 */ f32 direction[4];
    /* 0x50 */ struct Moby *owner;
    /* 0x54 */ u8 pad_54[0x4];
    /* 0x58 */ s32 timer;
    /* 0x5C */ f32 step;
    /* 0x60 */ f32 progress;
    /* 0x64 */ f32 speed;
} JobaBeamShotVars;

#endif /* PVARS_JOBA_BEAM_SHOT_H */
