#ifndef PVARS_SNIVELAK_MISSILE_H
#define PVARS_SNIVELAK_MISSILE_H

#include "structs/vector.h"
#include "common.h"

/*
 * Class 3918.
 * Its update: snivelak_missile_update.
 */
/* How far it is along each line of its path (0 to 1), and the speed of that. */
typedef struct SnivelakMissileTiming {
    /* 0x00 */ f32 progress[3];
    /* 0x0C */ u8 pad_0C[0x4];
    /* 0x10 */ f32 rate[3];
} SnivelakMissileTiming;

typedef struct SnivelakMissileVars {
    /* 0x00 */ Vec4 point[4];               /* the path: it moves along the 3 lines between them */
    /* 0x40 */ SnivelakMissileTiming timing;
    /* 0x5C */ u8 pad_5C[0xC];
    /* 0x68 */ s32 sound;
} SnivelakMissileVars;

#endif /* PVARS_SNIVELAK_MISSILE_H */
