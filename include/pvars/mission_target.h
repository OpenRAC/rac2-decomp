#ifndef PVARS_MISSION_TARGET_H
#define PVARS_MISSION_TARGET_H

#include "structs/moby_blocks.h"

/*
 * Class 3982.
 * Its update: mission_target_ship_update.
 */
typedef struct MissionTargetVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ u8 pad_020[0x160];
    /* 0x180 */ TargetInfo info;
    /* 0x1B0 */ HitReaction reaction;
    /* 0x260 */ s32 linked_moby;
    /* 0x264 */ s32 unk_264;
    /* 0x268 */ s32 sound;
    /* 0x26C */ s32 effect_id;
} MissionTargetVars;

typedef char MissionTargetVarsSizeCheck[(sizeof(MissionTargetVars) == 0x270) ? 1 : -1];

#endif /* PVARS_MISSION_TARGET_H */
