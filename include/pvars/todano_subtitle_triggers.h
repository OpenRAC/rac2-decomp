#ifndef PVARS_TODANO_SUBTITLE_TRIGGERS_H
#define PVARS_TODANO_SUBTITLE_TRIGGERS_H

#include "common.h"

/*
 * Class 3118.
 * Its update: UpdateTodanoSubtitleTriggers.
 */
typedef struct TodanoSubtitleTriggersVars {
    /* 0x00 */ s32 cuboid_index_00;
    /* 0x04 */ s32 cuboid_index_04;
    /* 0x08 */ s32 cuboid_index_08;
    /* 0x0C */ s32 linked_moby;
    /* 0x10 */ s32 timer;
    /* 0x14 */ u8 pad_14[0x1C];
} TodanoSubtitleTriggersVars;

typedef char TodanoSubtitleTriggersVarsSizeCheck[(sizeof(TodanoSubtitleTriggersVars) == 0x30) ? 1 : -1];

#endif /* PVARS_TODANO_SUBTITLE_TRIGGERS_H */
