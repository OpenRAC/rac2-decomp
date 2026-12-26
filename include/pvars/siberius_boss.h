#ifndef PVARS_SIBERIUS_BOSS_H
#define PVARS_SIBERIUS_BOSS_H

#include "common.h"

/* The private data of the object (Moby.pvars), as far as the code uses it. */
typedef struct SiberiusBossVars {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ s16 duration;
    /* 0x26 */ u8 pad_26[0x8];
    /* 0x2E */ u8 unk_2E;
    /* 0x2F */ u8 pad_2F[0x5];
    /* 0x34 */ u8 unk_34;
    /* 0x35 */ u8 pad_35[0x13B];
    /* 0x170 */ s32 cuboid_index;
    /* 0x174 */ s32 unk_174;
    /* 0x178 */ s32 unk_178;
    /* 0x17C */ s32 unk_17C;
    /* 0x180 */ u8 pad_180[0xC];
    /* 0x18C */ s32 request_key;
    /* 0x190 */ u8 pad_190[0x130];
    /* 0x2C0 */ f32 bank_2C0;
    /* 0x2C4 */ f32 bank_2C4;
    /* 0x2C8 */ u8 pad_2C8[0x118];
    /* 0x3E0 */ f32 unk_3E0[4];
    /* 0x3F0 */ u8 pad_3F0[0x20];
    /* 0x410 */ void *unk_410;
    /* 0x414 */ void *unk_414;
    /* 0x418 */ void *target;
    /* 0x41C */ u8 pad_41C[0x4];
    /* 0x420 */ s32 tier;
    /* 0x424 */ u8 pad_424[0x8];
    /* 0x42C */ s32 unk_42C;
    /* 0x430 */ f32 unk_430;
    /* 0x434 */ f32 unk_434;
    /* 0x438 */ u8 pad_438[0x4];
    /* 0x43C */ s32 unk_43C;
    /* 0x440 */ s32 unk_440;
    /* 0x444 */ s32 unk_444;
    /* 0x448 */ s32 length;
    /* 0x44C */ u8 pad_44C[0x4];
    /* 0x450 */ void *unk_450;
    /* 0x454 */ u8 pad_454[0x4];
    /* 0x458 */ s32 unk_458;
} SiberiusBossVars;

#endif /* PVARS_SIBERIUS_BOSS_H */
