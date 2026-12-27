#ifndef STRUCTS_LEVELS_LAVA_GUN_UPDATE_H
#define STRUCTS_LEVELS_LAVA_GUN_UPDATE_H

#include "common.h"

typedef struct DamoselHitRecord {
    float direction[4];
    u8 pad10[8];
    u8 type, active;
    u16 classId;
    int pad1C, flag;
    u8 pad24[12];
} __attribute__((aligned(16))) DamoselHitRecord;

#endif
