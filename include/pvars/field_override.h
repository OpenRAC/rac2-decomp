#ifndef PVARS_FIELD_OVERRIDE_H
#define PVARS_FIELD_OVERRIDE_H

#include "common.h"

/*
 * Class 2329.
 * Its update: field_override_update.
 */
typedef struct FieldOverrideVars {
    /* 0x00 */ s32 cuboid_index;
    /* 0x04 */ u8 pad_04[0x24];
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ s32 unk_2C;
    /* 0x30 */ u8 pad_30[0x10];
    /* 0x40 */ s32 unk_40;
    /* 0x44 */ u8 pad_44[0xC];
} FieldOverrideVars;

typedef char FieldOverrideVarsSizeCheck[(sizeof(FieldOverrideVars) == 0x50) ? 1 : -1];

#endif /* PVARS_FIELD_OVERRIDE_H */
