#ifndef PVARS_SLOT_EFFECT_H
#define PVARS_SLOT_EFFECT_H

#include "common.h"

/*
 * Class 4575.
 * Its update: slot_effect_update.
 */
typedef struct SlotEffectVars {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ s16 unk_02;
    /* 0x04 */ s16 delay;
    /* 0x06 */ u8 pad_06[0x2];
    /* 0x08 */ f32 big_scale;
    /* 0x0C */ f32 glow_scale;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ s32 aim_check;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ s32 unk_2C;
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ s32 unk_34;
    /* 0x38 */ s32 unk_38;
    /* 0x3C */ s32 slot_index;
    /* 0x40 */ f32 unk_40;
    /* 0x44 */ f32 spin_speed;
    /* 0x48 */ s32 unk_48;
} SlotEffectVars;

#endif /* PVARS_SLOT_EFFECT_H */
