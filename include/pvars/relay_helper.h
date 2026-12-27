#ifndef PVARS_RELAY_HELPER_H
#define PVARS_RELAY_HELPER_H

#include "common.h"

struct Moby;

/*
 * Class 1632.
 * Its update: hit_relay_update.
 */
typedef struct RelayHelperVars {
    /* 0x00 */ u8 pad_00[0x50];
    /* 0x50 */ struct Moby *parent;
    /* 0x54 */ s32 parent_class;
    /* 0x58 */ f32 damage_scale;
    /* 0x5C */ s32 joint_index;
} RelayHelperVars;

#endif /* PVARS_RELAY_HELPER_H */
