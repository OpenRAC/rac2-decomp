#ifndef PVARS_THREE_PART_TURRET_H
#define PVARS_THREE_PART_TURRET_H

#include "structs/vector.h"
#include "common.h"
#include "structs/moby.h"

struct Moby;

/*
 * Class 2485.
 * Its update: three_part_turret_update.
 */
typedef struct ThreePartTurretVars {
    /* 0x000 */ u8 pad_000[0x18];
    /* 0x018 */ void *unk_018;
    /* 0x01C */ u8 pad_01C[0xC];
    /* 0x028 */ s8 unk_028;
    /* 0x029 */ u8 pad_029[0x47];
    /* 0x070 */ s8 unk_070;
    /* 0x071 */ s8 unk_071;
    /* 0x072 */ s8 unk_072;
    /* 0x073 */ u8 pad_073[0x3];
    /* 0x076 */ s8 unk_076;
    /* 0x077 */ s8 unk_077;
    /* 0x078 */ u8 pad_078[0x4];
    /* 0x07C */ f32 unk_07C;
    /* 0x080 */ f32 unk_080;
    /* 0x084 */ f32 unk_084;
    /* 0x088 */ f32 unk_088;
    /* 0x08C */ f32 unk_08C;
    /* 0x090 */ f32 unk_090;
    /* 0x094 */ f32 unk_094;
    /* 0x098 */ u8 pad_098[0x4];
    /* 0x09C */ f32 unk_09C;
    /* 0x0A0 */ u8 pad_0A0[0x8];
    /* 0x0A8 */ s32 unk_0A8;
    /* 0x0AC */ u8 pad_0AC[0x20];
    /* 0x0CC */ s8 unk_0CC;
    /* 0x0CD */ s8 unk_0CD;
    /* 0x0CE */ s8 unk_0CE;
    /* 0x0CF */ s8 unk_0CF;
    /* 0x0D0 */ u8 pad_0D0[0x2];
    /* 0x0D2 */ s8 unk_0D2;
    /* 0x0D3 */ s8 unk_0D3;
    /* 0x0D4 */ u8 pad_0D4[0x1C];
    /* 0x0F0 */ s32 unk_0F0;
    /* 0x0F4 */ f32 unk_0F4;
    /* 0x0F8 */ u8 pad_0F8[0x18];
    /* 0x110 */ f32 unk_110;
    /* 0x114 */ f32 unk_114;
    /* 0x118 */ f32 unk_118;
    /* 0x11C */ f32 unk_11C;
    /* 0x120 */ f32 unk_120;
    /* 0x124 */ u8 pad_124[0x18];
    /* 0x13C */ f32 unk_13C;
    /* 0x140 */ f32 unk_140;
    /* 0x144 */ u8 pad_144[0xBC];
    /* 0x200 */ f32 unk_200[4];
    /* 0x210 */ f32 unk_210;
    /* 0x214 */ u8 pad_214[0x8];
    /* 0x21C */ f32 unk_21C;
    /* 0x220 */ f32 unk_220;
    /* 0x224 */ u8 pad_224[0xC];
    /* 0x230 */ s32 unk_230;
    /* 0x234 */ s32 unk_234;
    /* 0x238 */ f32 near_distance;
    /* 0x23C */ f32 far_distance;
    /* 0x240 */ s16 unk_240;
    /* 0x242 */ s16 unk_242;
    /* 0x244 */ s16 unk_244;
    /* 0x246 */ s16 alerted;
    /* 0x248 */ u8 pad_248[0x4];
    /* 0x24C */ s32 unk_24C;
    /* 0x250 */ s32 unk_250;
    /* 0x254 */ f32 range;
    /* 0x258 */ s32 path;
    /* 0x25C */ u8 turn[4];
    /* 0x260 */ f32 pitch;
    /* 0x264 */ s32 active;
    /* 0x268 */ f32 sway;
    /* 0x26C */ f32 tilt;
    /* 0x270 */ struct Moby *target_270;
    /* 0x274 */ struct Moby *target_274;
    /* 0x278 */ struct Moby *target_278;
    /* 0x27C */ f32 angle;
    /* 0x280 */ s32 trail_count;
    /* 0x284 */ s32 trail_index;
    /* 0x288 */ s32 unk_288;
    /* 0x28C */ s32 ticks;
    /* 0x290 */ s32 sound;
    /* 0x294 */ s32 open;
    /* 0x298 */ s32 unk_298;
    /* 0x29C */ f32 unk_29C;
    /* 0x2A0 */ u8 pad_2A0[0xB0];
    /* 0x350 */ Vec4 home;
    /* 0x360 */ f32 unk_360[4];
    /* 0x370 */ f32 glow_position_a[4];
    /* 0x380 */ f32 glow_position_b[4];
    /* 0x390 */ f32 unk_390;
    /* 0x394 */ u8 pad_394[0x4];
    /* 0x398 */ s32 unk_398;
} ThreePartTurretVars;

#endif /* PVARS_THREE_PART_TURRET_H */
