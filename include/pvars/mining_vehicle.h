#ifndef PVARS_MINING_VEHICLE_H
#define PVARS_MINING_VEHICLE_H

#include "common.h"

/*
 * Class 3823 (MOBY_CLASS_MINING_VEHICLE).
 * Its update: mining_vehicle_update.
 */
typedef struct MiningVehicleVars {
    /* 0x000 */ f32 vel[4];
    /* 0x010 */ u8 pad_010[0x10];
    /* 0x020 */ f32 roll;
    /* 0x024 */ f32 pitch;
    /* 0x028 */ f32 yaw;
    /* 0x02C */ u8 pad_02C[0x4];
    /* 0x030 */ f32 home[4];
    /* 0x040 */ u8 pad_040[0x8];
    /* 0x048 */ f32 bob_phase;
    /* 0x04C */ f32 bob_offset;
    /* 0x050 */ f32 sway[2];
    /* 0x058 */ f32 last_z;
    /* 0x05C */ f32 throttle;
    /* 0x060 */ f32 health;
    /* 0x064 */ u8 pad_064[0x4];
    /* 0x068 */ f32 unk_068;
    /* 0x06C */ void *unk_06C;
    /* 0x070 */ u8 pad_070[0x4];
    /* 0x074 */ u32 unk_074;
    /* 0x078 */ f32 power;
    /* 0x07C */ s16 unk_07C;
    /* 0x07E */ u8 pad_07E[0xA];
    /* 0x088 */ s16 unk_088;
    /* 0x08A */ u8 unk_08A;
    /* 0x08B */ u8 hit_cooldown;
    /* 0x08C */ s16 unk_08C;
    /* 0x08E */ u8 pad_08E[0x2];
    /* 0x090 */ u8 flash[7];
    /* 0x097 */ u8 flash_rgb[3];
    /* 0x09A */ u8 pad_09A[0x6];
    /* 0x0A0 */ void *last_hit;
    /* 0x0A4 */ s32 unk_0A4;
    /* 0x0A8 */ s32 unk_0A8;
    /* 0x0AC */ u8 pad_0AC[0xC4];
    /* 0x170 */ f32 angle[3];
    /* 0x17C */ f32 unk_17C;
    /* 0x180 */ f32 rate[3];
    /* 0x18C */ s32 sound;
    /* 0x190 */ s32 unk_190;
    /* 0x194 */ s32 unk_194;
    /* 0x198 */ void *request_key;
    /* 0x19C */ s32 unk_19C;
    /* 0x1A0 */ void *request;
    /* 0x1A4 */ s32 unk_1A4;
    /* 0x1A8 */ s32 unk_1A8;
    /* 0x1AC */ s32 unk_1AC;
    /* 0x1B0 */ s32 unk_1B0;
    /* 0x1B4 */ s32 unk_1B4;
    /* 0x1B8 */ u8 pad_1B8[0x8];
    /* 0x1C0 */ f32 trail[4];
    /* 0x1D0 */ u8 pad_1D0[0x20];
} MiningVehicleVars;

typedef char MiningVehicleVarsSizeCheck[(sizeof(MiningVehicleVars) == 0x1F0) ? 1 : -1];

#endif /* PVARS_MINING_VEHICLE_H */
