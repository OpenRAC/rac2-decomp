#ifndef PVARS_TODANO_PATH_DRIVER_H
#define PVARS_TODANO_PATH_DRIVER_H

#include "common.h"

/*
 * Class 4005 (MOBY_CLASS_TODANO_PATH_DRIVER).
 * Its update: UpdateTodanoPathDriver.
 */
typedef struct TodanoPathDriverVars {
    /* 0x00 */ u8 pad_00[0x50];
    /* 0x50 */ s32 path0;
    /* 0x54 */ s32 path1;
    /* 0x58 */ s32 path2;
    /* 0x5C */ s32 trigger;
    /* 0x60 */ s32 child;
    /* 0x64 */ u8 pad_64[0xC];
    /* 0x70 */ f32 position[4];
    /* 0x80 */ f32 rotation[4];
    /* 0x90 */ f32 length;
    /* 0x94 */ f32 phase0;
    /* 0x98 */ f32 phase1;
    /* 0x9C */ f32 phase2;
    /* 0xA0 */ f32 progress;
    /* 0xA4 */ f32 velocity;
    /* 0xA8 */ s32 timer;
    /* 0xAC */ s32 sound;
    /* 0xB0 */ s32 sound_timer;
} TodanoPathDriverVars;

#endif /* PVARS_TODANO_PATH_DRIVER_H */
