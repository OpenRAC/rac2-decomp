#ifndef PVARS_YEEDIL_TURRET_H
#define PVARS_YEEDIL_TURRET_H

#include "common.h"

/* The private data of the object (Moby.pvars), as far as the code uses it. */
typedef struct YeedilTurretVars {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ u8 pad_24[0xCC];
    /* 0xF0 */ f32 motion[4];
    /* 0x100 */ u8 pad_100[0x40];
    /* 0x140 */ f32 unk_140[4];
    /* 0x150 */ u32 owner;
    /* 0x154 */ u8 pad_154[0xC];
    /* 0x160 */ s32 unk_160;
    /* 0x164 */ u8 pad_164[0x1C];
    /* 0x180 */ f32 unk_180[4];
    /* 0x190 */ f32 unk_190[4];
    /* 0x1A0 */ f32 phase;
    /* 0x1A4 */ u8 pad_1A4[0x4];
    /* 0x1A8 */ f32 yaw;
    /* 0x1AC */ f32 pitch;
    /* 0x1B0 */ void *unk_1B0;
    /* 0x1B4 */ u8 pad_1B4[0x4];
    /* 0x1B8 */ s32 unk_1B8;
} YeedilTurretVars;

#endif /* PVARS_YEEDIL_TURRET_H */
