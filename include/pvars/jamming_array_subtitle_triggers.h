#ifndef PVARS_JAMMING_ARRAY_SUBTITLE_TRIGGERS_H
#define PVARS_JAMMING_ARRAY_SUBTITLE_TRIGGERS_H

#include "common.h"

/*
 * Class 4712.
 * Its update: UpdateJammingArraySubtitleTriggers.
 */
typedef struct JammingArraySubtitleTriggersVars {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 pad_08[0x8];
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ u8 pad_14[0xC];
} JammingArraySubtitleTriggersVars;

typedef char JammingArraySubtitleTriggersVarsSizeCheck[(sizeof(JammingArraySubtitleTriggersVars) == 0x20) ? 1 : -1];

#endif /* PVARS_JAMMING_ARRAY_SUBTITLE_TRIGGERS_H */
