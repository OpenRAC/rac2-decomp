#ifndef PVARS_JOBA_SUBTITLE_TRIGGERS_H
#define PVARS_JOBA_SUBTITLE_TRIGGERS_H

#include "common.h"

/*
 * Class 3117.
 * Its update: joba_subtitle_triggers_update.
 */
typedef struct JobaSubtitleTriggersVars {
    /* 0x00 */ s32 cuboid_index;
    /* 0x04 */ s32 area_04;
    /* 0x08 */ s32 timer_08;
    /* 0x0C */ s32 area_0C;
    /* 0x10 */ s32 timer_10;
    /* 0x14 */ u8 pad_14[0xC];
} JobaSubtitleTriggersVars;

typedef char JobaSubtitleTriggersVarsSizeCheck[(sizeof(JobaSubtitleTriggersVars) == 0x20) ? 1 : -1];

#endif /* PVARS_JOBA_SUBTITLE_TRIGGERS_H */
