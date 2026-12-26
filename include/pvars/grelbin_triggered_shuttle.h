#ifndef PVARS_GRELBIN_TRIGGERED_SHUTTLE_H
#define PVARS_GRELBIN_TRIGGERED_SHUTTLE_H

#include "common.h"

/*
 * Class 4592.
 * Its update: UpdateGrelbinTriggeredShuttle.
 */
typedef struct GrelbinTriggeredShuttleVars {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ u8 pad_10[0xC];
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ f32 target_20[4];
    /* 0x30 */ f32 target_30[4];
    /* 0x40 */ s32 sound;
    /* 0x44 */ u8 pad_44[0xC];
} GrelbinTriggeredShuttleVars;

typedef char GrelbinTriggeredShuttleVarsSizeCheck[(sizeof(GrelbinTriggeredShuttleVars) == 0x50) ? 1 : -1];

#endif /* PVARS_GRELBIN_TRIGGERED_SHUTTLE_H */
