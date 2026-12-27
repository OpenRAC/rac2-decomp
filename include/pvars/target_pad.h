#ifndef PVARS_TARGET_PAD_H
#define PVARS_TARGET_PAD_H

#include "common.h"

/*
 * Class 4621.
 * Its update: target_pad_update.
 */
typedef struct TargetPadVars {
    /* 0x00 */ s32 group; /* 0x0: handed to cam_start_path once, then -1 */
    /* 0x04 */ f32 phase; /* 0x4: colour pulse angle */
    /* 0x08 */ s32 cuboid; /* 0x8: IsPointInCuboid index, negative for none */
    /* 0x0C */ s32 linked; /* 0xC: 0x100-byte record at g_moby_pool_start_l17, -1 for none */
    /* 0x10 */ f32 speed; /* 0x10: given to the player block when nonzero */
} TargetPadVars;

#endif /* PVARS_TARGET_PAD_H */
