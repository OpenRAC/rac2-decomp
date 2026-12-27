#ifndef STRUCTS_SYSTEM_INIT_RAIL_GROUP_MEMBERS_H
#define STRUCTS_SYSTEM_INIT_RAIL_GROUP_MEMBERS_H

#include "common.h"

typedef struct Rail {
    int count;
    int unused[3];
    float point[0][4];
} Rail;

typedef struct PrivateData {
    int railIndex;
    float f04, f08;
    int i0c;
    float position, step;
    int i18, i1c;
    float vector20[4];
    float primary[3][4];
    Rail *rail;
    int i64;
    float f68, f6c;
    u16 closed, enabled, u74, u76;
    float scale, spacing, phase, speed;
    int i88;
    char pad8c[0x14];
    float secondary[3][4];
} PrivateData;

#endif
