#ifndef PVARS_BOLDAN_CLOCK_H
#define PVARS_BOLDAN_CLOCK_H

#include "common.h"

/*
 * Class 3741.
 * Its update: UpdateBoldanClock.
 */
typedef struct BoldanClockVars {
    /* 0x00 */ s32 initial_hour;
    /* 0x04 */ s32 sec;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ void *hand_10;
    /* 0x14 */ void *hand_14;
    /* 0x18 */ s32 sound;
    /* 0x1C */ u8 pad_1C[0x4];
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ u8 pad_2C[0x4];
} BoldanClockVars;

typedef char BoldanClockVarsSizeCheck[(sizeof(BoldanClockVars) == 0x30) ? 1 : -1];

#endif /* PVARS_BOLDAN_CLOCK_H */
