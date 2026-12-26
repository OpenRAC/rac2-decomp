#ifndef PVARS_SPACE_SHIP_H
#define PVARS_SPACE_SHIP_H

#include "common.h"

/* The private data of the object (Moby.pvars), as far as the code uses it. */
typedef struct SpaceShipVars {
    /* 0x00 */ u8 pad_00[0x110];
    /* 0x110 */ f32 unk_110;
    /* 0x114 */ f32 unk_114;
    /* 0x118 */ u8 pad_118[0xC];
    /* 0x124 */ f32 accel;
    /* 0x128 */ f32 brake_128;
    /* 0x12C */ f32 max_speed;
    /* 0x130 */ u8 pad_130[0xD0];
    /* 0x200 */ f32 unk_200[4];
    /* 0x210 */ u8 pad_210[0x1CC];
    /* 0x3DC */ f32 unk_3DC;
    /* 0x3E0 */ f32 unk_3E0;
    /* 0x3E4 */ u8 pad_3E4[0x2C];
    /* 0x410 */ f32 unk_410;
    /* 0x414 */ f32 unk_414;
    /* 0x418 */ u8 pad_418[0x28];
    /* 0x440 */ void *unk_440;
    /* 0x444 */ u8 pad_444[0x14];
    /* 0x458 */ s32 brake_458;
    /* 0x45C */ u8 pad_45C[0x4];
    /* 0x460 */ s16 space_ship_tilt;
} SpaceShipVars;

#endif /* PVARS_SPACE_SHIP_H */
