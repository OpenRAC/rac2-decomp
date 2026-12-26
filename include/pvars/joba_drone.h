#ifndef PVARS_JOBA_DRONE_H
#define PVARS_JOBA_DRONE_H

#include "common.h"

/* The private data of the object (Moby.pvars), as far as the code uses it. */
typedef struct JobaDroneVars {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ s16 unk_24;
    /* 0x26 */ u8 pad_26[0x8];
    /* 0x2E */ u8 unk_2E;
    /* 0x2F */ u8 pad_2F[0x1];
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ u8 pad_34[0x1C];
    /* 0x50 */ s16 unk_50;
    /* 0x52 */ s16 unk_52;
    /* 0x54 */ u8 pad_54[0x38];
    /* 0x8C */ f32 unk_8C;
    /* 0x90 */ u8 pad_90[0x70];
    /* 0x100 */ f32 motion[4];
    /* 0x110 */ u8 pad_110[0x50];
    /* 0x160 */ s32 unk_160;
    /* 0x164 */ u8 pad_164[0x4C];
    /* 0x1B0 */ f32 unk_1B0[4];
    /* 0x1C0 */ s32 unk_1C0;
    /* 0x1C4 */ void *unk_1C4;
    /* 0x1C8 */ f32 unk_1C8;
    /* 0x1CC */ f32 unk_1CC;
    /* 0x1D0 */ f32 unk_1D0;
    /* 0x1D4 */ s32 unk_1D4;
    /* 0x1D8 */ f32 unk_1D8;
    /* 0x1DC */ s32 slot;
    /* 0x1E0 */ s32 unk_1E0;
    /* 0x1E4 */ u32 unk_1E4;
    /* 0x1E8 */ s16 unk_1E8;
    /* 0x1EA */ s16 unk_1EA;
    /* 0x1EC */ s16 unk_1EC;
    /* 0x1EE */ s16 delay;
    /* 0x1F0 */ s32 unk_1F0;
    /* 0x1F4 */ s32 unk_1F4;
    /* 0x1F8 */ s32 unk_1F8;
    /* 0x1FC */ s16 mode;
    /* 0x1FE */ s16 unk_1FE;
    /* 0x200 */ u8 pad_200[0xDC];
    /* 0x2DC */ f32 sway;
    /* 0x2E0 */ f32 sway_step;
    /* 0x2E4 */ u8 pad_2E4[0xA];
    /* 0x2EE */ s16 unk_2EE;
} JobaDroneVars;

#endif /* PVARS_JOBA_DRONE_H */
