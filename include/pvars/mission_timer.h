#ifndef PVARS_MISSION_TIMER_H
#define PVARS_MISSION_TIMER_H

#include "common.h"

/*
 * Class 3822.
 * Its update: mission_timer_update.
 */
typedef struct MissionTimerVars {
    /* 0x00 */ f32 *unk_00;
    /* 0x04 */ u8 pad_04[0x1C];
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ u8 pad_28[0x4];
    /* 0x2C */ s32 timer_2C;
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ s32 timer_34;
    /* 0x38 */ s32 unk_38;
    /* 0x3C */ u8 pad_3C[0x4];
} MissionTimerVars;

typedef char MissionTimerVarsSizeCheck[(sizeof(MissionTimerVars) == 0x40) ? 1 : -1];

#endif /* PVARS_MISSION_TIMER_H */
