#ifndef PVARS_COMPANION_CARRIER_H
#define PVARS_COMPANION_CARRIER_H

#include "common.h"
#include "structs/moby.h"

struct Moby;

/*
 * Class 3718.
 * Its update: companion_carrier_update.
 */
typedef struct CompanionCarrierVars {
    /* 0x00 */ s32 cuboid_index;
    /* 0x04 */ s32 cuboid;
    /* 0x08 */ s32 is_free;
    /* 0x0C */ s32 linked_moby;
    /* 0x10 */ struct Moby *child;
    /* 0x14 */ f32 bob_phase;
    /* 0x18 */ f32 bob_offset;
    /* 0x1C */ u8 pad_1C[0x4];
} CompanionCarrierVars;

typedef char CompanionCarrierVarsSizeCheck[(sizeof(CompanionCarrierVars) == 0x20) ? 1 : -1];

#endif /* PVARS_COMPANION_CARRIER_H */
