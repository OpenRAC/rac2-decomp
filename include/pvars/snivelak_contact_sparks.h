#ifndef PVARS_SNIVELAK_CONTACT_SPARKS_H
#define PVARS_SNIVELAK_CONTACT_SPARKS_H

#include "common.h"

/*
 * Class 4347.
 * Its update: UpdateSnivelakContactSparks.
 */
typedef struct SnivelakContactSparksVars {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 cuboid_index;
    /* 0x0C */ s32 loop_handle;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ f32 unk_1C;
} SnivelakContactSparksVars;

typedef char SnivelakContactSparksVarsSizeCheck[(sizeof(SnivelakContactSparksVars) == 0x20) ? 1 : -1];

#endif /* PVARS_SNIVELAK_CONTACT_SPARKS_H */
