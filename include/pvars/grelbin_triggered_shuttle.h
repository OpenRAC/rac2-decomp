#ifndef PVARS_GRELBIN_TRIGGERED_SHUTTLE_H
#define PVARS_GRELBIN_TRIGGERED_SHUTTLE_H

#include "common.h"

/*
 * Class 4592.
 * Its update: UpdateGrelbinTriggeredShuttle.
 */
typedef struct GrelbinTriggeredShuttleVars {
    /* 0x00 */ f32 rise;
    /* 0x04 */ f32 reach;
    /* 0x08 */ f32 speed;
    /* 0x0C */ f32 beam_length;
    /* 0x10 */ u8 pad_10[0xC];
    /* 0x1C */ s32 switch_moby;
    /* 0x20 */ f32 start_place[4];
    /* 0x30 */ f32 far_place[4];
    /* 0x40 */ s32 sound;
    /* 0x44 */ u8 pad_44[0xC];
} GrelbinTriggeredShuttleVars;

typedef char GrelbinTriggeredShuttleVarsSizeCheck[(sizeof(GrelbinTriggeredShuttleVars) == 0x50) ? 1 : -1];

#endif /* PVARS_GRELBIN_TRIGGERED_SHUTTLE_H */
