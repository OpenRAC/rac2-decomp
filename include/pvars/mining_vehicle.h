#ifndef PVARS_MINING_VEHICLE_H
#define PVARS_MINING_VEHICLE_H

#include "common.h"

/*
 * Class 3823 (MOBY_CLASS_MINING_VEHICLE).
 * Its update: mining_vehicle_update.
 */
typedef struct MiningVehicleVars {
    /* 0x000 */ f32 unk_000[4];
    /* 0x010 */ u8 pad_010[0x64];
    /* 0x074 */ u32 unk_074;
    /* 0x078 */ u8 pad_078[0x10];
    /* 0x088 */ s16 unk_088;
    /* 0x08A */ u8 unk_08A;
    /* 0x08B */ u8 pad_08B[0x10D];
    /* 0x198 */ void *request_key;
    /* 0x19C */ u8 pad_19C[0x4];
    /* 0x1A0 */ void *request;
    /* 0x1A4 */ u8 pad_1A4[0x4C];
} MiningVehicleVars;

typedef char MiningVehicleVarsSizeCheck[(sizeof(MiningVehicleVars) == 0x1F0) ? 1 : -1];

#endif /* PVARS_MINING_VEHICLE_H */
