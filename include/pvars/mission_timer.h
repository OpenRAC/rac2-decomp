#ifndef PVARS_MISSION_TIMER_H
#define PVARS_MISSION_TIMER_H

#include "common.h"

/*
 * Class 3822.
 * Its update: mission_timer_update.
 */
typedef struct MissionTimerVars {
    /* 0x00 */ f32 *health_source;
    /* 0x04 */ u8 pad_04[0x1C];
    /* 0x20 */ s32 entity_index;
    /* 0x24 */ s32 is_warning;
    /* 0x28 */ u8 pad_28[0x4];
    /* 0x2C */ s32 timer_2C;
    /* 0x30 */ s32 time_left;
    /* 0x34 */ s32 timer_34;
    /* 0x38 */ s32 warning_time;
    /* 0x3C */ u8 pad_3C[0x4];
} MissionTimerVars;

typedef char MissionTimerVarsSizeCheck[(sizeof(MissionTimerVars) == 0x40) ? 1 : -1];

#endif /* PVARS_MISSION_TIMER_H */
