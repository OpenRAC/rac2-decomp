#ifndef PVARS_SLIDING_DOOR4526_H
#define PVARS_SLIDING_DOOR4526_H

#include "common.h"

/*
 * Classes 4526, 4527, 4531, 4532.
 * Its update: sliding_l18_door_update.
 */
typedef struct SlidingDoor4526Vars {
    /* 0x00 */ u8 pad_00[0x30];
    /* 0x30 */ f32 unk_30[4];
    /* 0x40 */ f32 unk_40[4];
    /* 0x50 */ f32 unk_50[4];
    /* 0x60 */ f32 unk_60;
    /* 0x64 */ f32 unk_64;
    /* 0x68 */ s32 unk_68;
    /* 0x6C */ s32 unk_6C;
    /* 0x70 */ s32 unk_70;
    /* 0x74 */ s32 unk_74;
    /* 0x78 */ u8 pad_78[0x8];
} SlidingDoor4526Vars;

typedef char SlidingDoor4526VarsSizeCheck[(sizeof(SlidingDoor4526Vars) == 0x80) ? 1 : -1];

#endif /* PVARS_SLIDING_DOOR4526_H */
