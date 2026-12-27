#ifndef PVARS_FELTZIN_CHALLENGE_H
#define PVARS_FELTZIN_CHALLENGE_H

#include "common.h"

/*
 * Class 4355.
 * Its update: feltzin_challenge_controller_update.
 */
typedef struct FeltzinChallengeVars {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ u8 pad_14[0xC];
    /* 0x20 */ s32 path;
    /* 0x24 */ s32 owner;
    /* 0x28 */ s32 target;
    /* 0x2C */ s32 next_moby;
    /* 0x30 */ u8 pad_30[0x4];
    /* 0x34 */ s32 stage;
    /* 0x38 */ u8 pad_38[0x8];
    /* 0x40 */ s32 warmup;
    /* 0x44 */ s32 delay;
    /* 0x48 */ s32 first;
    /* 0x4C */ s32 second;
    /* 0x50 */ s32 third;
    /* 0x54 */ s32 fourth;
    /* 0x58 */ s32 fifth;
    /* 0x5C */ s32 timeout;
} FeltzinChallengeVars;

typedef char FeltzinChallengeVarsSizeCheck[(sizeof(FeltzinChallengeVars) == 0x60) ? 1 : -1];

#endif /* PVARS_FELTZIN_CHALLENGE_H */
