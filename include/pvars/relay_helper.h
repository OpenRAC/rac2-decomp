#ifndef PVARS_RELAY_HELPER_H
#define PVARS_RELAY_HELPER_H

#include "common.h"

/*
 * Class 1632.
 * Its update: hit_relay_helper_update.
 */
typedef struct RelayHelperVars {
    /* 0x00 */ u8 pad_00[0x50];
    /* 0x50 */ u32 parent;
    /* 0x54 */ s32 unk_54;
    /* 0x58 */ f32 unk_58;
    /* 0x5C */ s32 joint_index;
} RelayHelperVars;

#endif /* PVARS_RELAY_HELPER_H */
