#ifndef PVARS_CHARGED_SHOT_H
#define PVARS_CHARGED_SHOT_H

#include "common.h"

/*
 * Class 1523.
 * Its update: UpdateChargedBlast, charged_shot_update.
 */
typedef struct ChargedShotVars {
    /* 0x00 */ f32 unk_00[4];
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ u8 pad_18[0x14];
    /* 0x2C */ s16 unk_2C;
    /* 0x2E */ s16 unk_2E;
    /* 0x30 */ f32 unk_30[4];
    /* 0x40 */ s16 unk_40;
    /* 0x42 */ s16 unk_42;
    /* 0x44 */ void *unk_44;
    /* 0x48 */ u8 pad_48[0x8];
    /* 0x50 */ f32 unk_50[4];
} ChargedShotVars;

#endif /* PVARS_CHARGED_SHOT_H */
