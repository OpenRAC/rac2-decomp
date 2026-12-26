#ifndef PVARS_AMMO_PICKUP2784_H
#define PVARS_AMMO_PICKUP2784_H

#include "common.h"

/*
 * Classes 2784, 3291 (MOBY_CLASS_AMMO).
 * Its update: AmmoPickupUpdate.
 */
typedef struct AmmoPickup2784Vars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ f32 unk_10[4];
    /* 0x20 */ u8 pad_20[0x28];
    /* 0x48 */ f32 unk_48;
    /* 0x4C */ u8 pad_4C[0x10];
    /* 0x5C */ u8 unk_5C;
    /* 0x5D */ u8 pad_5D[0x3];
    /* 0x60 */ s32 unk_60;
    /* 0x64 */ u8 pad_64[0x4];
    /* 0x68 */ s32 unk_68;
    /* 0x6C */ u8 pad_6C[0x8];
    /* 0x74 */ f32 unk_74;
    /* 0x78 */ f32 unk_78;
    /* 0x7C */ s32 timer;
} AmmoPickup2784Vars;

typedef char AmmoPickup2784VarsSizeCheck[(sizeof(AmmoPickup2784Vars) == 0x80) ? 1 : -1];

#endif /* PVARS_AMMO_PICKUP2784_H */
