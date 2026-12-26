#ifndef PVARS_DAMOSEL_ORBIT_BOSS_PART_H
#define PVARS_DAMOSEL_ORBIT_BOSS_PART_H

#include "common.h"

/* The private data of the object (Moby.pvars), as far as the code uses it. */
typedef struct DamoselOrbitBossPartVars {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ f32 health_ratio;
    /* 0x24 */ s16 unk_24;
    /* 0x26 */ s16 timer;
} DamoselOrbitBossPartVars;

#endif /* PVARS_DAMOSEL_ORBIT_BOSS_PART_H */
