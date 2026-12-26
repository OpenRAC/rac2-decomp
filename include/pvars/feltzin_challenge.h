#ifndef PVARS_FELTZIN_CHALLENGE_H
#define PVARS_FELTZIN_CHALLENGE_H

#include "common.h"

/*
 * Class 4355.
 * Its update: feltzin_challenge_controller_update.
 */
typedef struct FeltzinChallengeVars {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ u8 pad_28[0x4];
    /* 0x2C */ s32 unk_2C;
    /* 0x30 */ u8 pad_30[0x10];
    /* 0x40 */ s32 timer_40;
    /* 0x44 */ s32 timer_44;
    /* 0x48 */ s32 timer_48;
    /* 0x4C */ u8 pad_4C[0xC];
    /* 0x58 */ s32 timer_58;
    /* 0x5C */ u8 pad_5C[0x4];
} FeltzinChallengeVars;

typedef char FeltzinChallengeVarsSizeCheck[(sizeof(FeltzinChallengeVars) == 0x60) ? 1 : -1];

#endif /* PVARS_FELTZIN_CHALLENGE_H */
