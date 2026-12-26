#ifndef PVARS_CHAIN_CREATURE_H
#define PVARS_CHAIN_CREATURE_H

#include "structs/moby_blocks.h"

/*
 * Class 3402.
 * Its update: UpdateRotorGroupState.
 */
typedef struct ChainCreatureVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ TargetInfo info;
    /* 0x050 */ AimTarget aim;
    /* 0x070 */ ColorFade fade;
    /* 0x080 */ JointTurn joint1_turn;
    /* 0x100 */ f32 points[4];
    /* 0x110 */ u8 pad_110[0xA0];
    /* 0x1B0 */ f32 unk_1B0[4];
    /* 0x1C0 */ f32 segments[14][4];
    /* 0x2A0 */ f32 rot_velocity[4];
    /* 0x2B0 */ u8 pad_2B0[0x24];
    /* 0x2D4 */ f32 unk_2D4;
    /* 0x2D8 */ u8 pad_2D8[0x8];
    /* 0x2E0 */ f32 unk_2E0;
    /* 0x2E4 */ s32 unk_2E4;
    /* 0x2E8 */ u8 pad_2E8[0x4];
    /* 0x2EC */ s16 unk_2EC;
    /* 0x2EE */ u8 pad_2EE[0x2];
    /* 0x2F0 */ f32 lengths[13];
    /* 0x324 */ s32 path;
    /* 0x328 */ s32 sees_target;
    /* 0x32C */ f32 speed;
    /* 0x330 */ u8 pad_330[0x28];
    /* 0x358 */ s32 linked_moby;
    /* 0x35C */ f32 texture_shift;
    /* 0x360 */ f32 damage_taken;
    /* 0x364 */ s32 attacker;
    /* 0x368 */ u8 pad_368[0x4];
    /* 0x36C */ s32 aim_target;
    /* 0x370 */ s16 path_point;
    /* 0x372 */ u8 pad_372[0x2];
    /* 0x374 */ s16 unk_374;
    /* 0x376 */ s16 unk_376;
    /* 0x378 */ s16 links_hit;
    /* 0x37A */ u8 pad_37A[0x6];
    /* 0x380 */ u8 joints_on[6];
    /* 0x386 */ u8 pad_386[0x6];
    /* 0x38C */ s32 sound;
} ChainCreatureVars;

typedef char ChainCreatureVarsSizeCheck[(sizeof(ChainCreatureVars) == 0x390) ? 1 : -1];

#endif /* PVARS_CHAIN_CREATURE_H */
