#ifndef PVARS_DAMOSEL_ORBIT_BOSS_PART_H
#define PVARS_DAMOSEL_ORBIT_BOSS_PART_H

#include "structs/moby_blocks.h"

/*
 * Class 4623.
 * Its update: boss_part_update.
 */
typedef struct DamoselOrbitBossPartVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ TargetInfo info;
    /* 0x050 */ MoveController move;
    /* 0x140 */ HitReaction reaction;
    /* 0x1F0 */ BreakableParts parts;
    /* 0x204 */ u8 pad_204[0xC];
    /* 0x210 */ AimTarget aim;
} DamoselOrbitBossPartVars;

typedef char DamoselOrbitBossPartVarsSizeCheck[(sizeof(DamoselOrbitBossPartVars) == 0x230) ? 1 : -1];

#endif /* PVARS_DAMOSEL_ORBIT_BOSS_PART_H */
