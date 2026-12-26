#ifndef PVARS_ROTATING_TRIGGER_H
#define PVARS_ROTATING_TRIGGER_H

#include "common.h"

/*
 * Class 3792.
 * Its update: rotating_trigger_update.
 */
typedef struct RotatingTriggerVars {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ u8 unk_08;
    /* 0x09 */ u8 unk_09;
    /* 0x0A */ u8 unk_0A;
    /* 0x0B */ u8 enabled;
    /* 0x0C */ s32 group_id;
    /* 0x10 */ u8 unk_10;
    /* 0x11 */ u8 unk_11;
    /* 0x12 */ u8 unk_12;
    /* 0x13 */ u8 unk_13;
    /* 0x14 */ u8 pad_14[0xC];
} RotatingTriggerVars;

typedef char RotatingTriggerVarsSizeCheck[(sizeof(RotatingTriggerVars) == 0x20) ? 1 : -1];

#endif /* PVARS_ROTATING_TRIGGER_H */
