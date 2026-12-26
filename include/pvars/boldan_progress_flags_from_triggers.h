#ifndef PVARS_BOLDAN_PROGRESS_FLAGS_FROM_TRIGGERS_H
#define PVARS_BOLDAN_PROGRESS_FLAGS_FROM_TRIGGERS_H

#include "common.h"

/*
 * Class 4528.
 * Its update: boldan_set_progress_flags_from_triggers.
 */
typedef struct BoldanProgressFlagsFromTriggersVars {
    /* 0x00 */ s32 cuboid_index_00;
    /* 0x04 */ s32 cuboid_index_04;
    /* 0x08 */ s32 cuboid_index_08;
    /* 0x0C */ s32 cuboid_index_0C;
    /* 0x10 */ s32 trigger_moby;
    /* 0x14 */ u8 pad_14[0xC];
} BoldanProgressFlagsFromTriggersVars;

typedef char BoldanProgressFlagsFromTriggersVarsSizeCheck[(sizeof(BoldanProgressFlagsFromTriggersVars) == 0x20) ? 1 : -1];

#endif /* PVARS_BOLDAN_PROGRESS_FLAGS_FROM_TRIGGERS_H */
