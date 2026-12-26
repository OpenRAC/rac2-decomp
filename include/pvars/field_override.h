#ifndef PVARS_FIELD_OVERRIDE_H
#define PVARS_FIELD_OVERRIDE_H

#include "structs/vector.h"
#include "common.h"

/*
 * Class 2329.
 * Its update: field_override_update.
 */
typedef struct FieldOverrideVars {
    /* 0x00 */ s32 cuboid_index;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ s16 unk_1C;
    /* 0x1E */ s16 unk_1E;
    /* 0x20 */ u8 flags[4];
    /* 0x24 */ s16 unk_24;
    /* 0x26 */ s16 unk_26;
    /* 0x28 */ s32 is_active;
    /* 0x2C */ s32 camera;
    /* 0x30 */ Vec4 vector30;
    /* 0x40 */ s32 watched_group;
    /* 0x44 */ u8 pad_44[0xC];
} FieldOverrideVars;

typedef char FieldOverrideVarsSizeCheck[(sizeof(FieldOverrideVars) == 0x50) ? 1 : -1];

#endif /* PVARS_FIELD_OVERRIDE_H */
