#ifndef PVARS_FLYING_AWAY_H
#define PVARS_FLYING_AWAY_H

#include "common.h"

/*
 * Classes 2795, 4388.
 * Its update: flying_away_update.
 */
typedef struct FlyingAwayVars {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ f32 speed;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ u8 pad_14[0xC];
} FlyingAwayVars;

typedef char FlyingAwayVarsSizeCheck[(sizeof(FlyingAwayVars) == 0x20) ? 1 : -1];

#endif /* PVARS_FLYING_AWAY_H */
