#ifndef PVARS_SNIVELAK_CONTACT_SPARKS_H
#define PVARS_SNIVELAK_CONTACT_SPARKS_H

#include "common.h"

/*
 * Class 4347.
 * Its update: UpdateSnivelakContactSparks.
 */
typedef struct SnivelakContactSparksVars {
    /* 0x00 */ s32 linked_moby;
    /* 0x04 */ s32 watched_group;
    /* 0x08 */ s32 cuboid_index;
    /* 0x0C */ s32 loop_handle;
    /* 0x10 */ f32 offset_u;
    /* 0x14 */ f32 step_u;
    /* 0x18 */ f32 offset_v;
    /* 0x1C */ f32 step_v;
} SnivelakContactSparksVars;

typedef char SnivelakContactSparksVarsSizeCheck[(sizeof(SnivelakContactSparksVars) == 0x20) ? 1 : -1];

#endif /* PVARS_SNIVELAK_CONTACT_SPARKS_H */
