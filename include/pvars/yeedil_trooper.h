#ifndef PVARS_YEEDIL_TROOPER_H
#define PVARS_YEEDIL_TROOPER_H

#include "structs/moby_blocks.h"

struct Moby;

/*
 * Class 4851.
 * Its update: trooper_update.
 */
typedef struct YeedilTrooperVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ TargetInfo info;
    /* 0x050 */ MoveController move;
    /* 0x140 */ HitReaction reaction;
    /* 0x1F0 */ AimTarget aim;
    /* 0x210 */ BreakableParts parts;
    /* 0x224 */ u8 pad_224[0xC];
    /* 0x230 */ s32 aim_target;
    /* 0x234 */ u8 pad_234[0x20];
    /* 0x254 */ Moby *child_254;
    /* 0x258 */ Moby *child_258;
    /* 0x25C */ Moby *child_25C;
    /* 0x260 */ f32 side_x;
    /* 0x264 */ f32 side_y;
    /* 0x268 */ s32 unk_268;
    /* 0x26C */ u8 pad_26C[0x4];
    /* 0x270 */ u8 bytes_270[0xC];
    /* 0x27C */ s32 keeps_distance;
    /* 0x280 */ struct Moby *target;
    /* 0x284 */ f32 gun_yaw;
    /* 0x288 */ f32 gun_turn;
    /* 0x28C */ f32 gun_turn_velocity;
    /* 0x290 */ u8 pad_290[0x40];
} YeedilTrooperVars;

typedef char YeedilTrooperVarsSizeCheck[(sizeof(YeedilTrooperVars) == 0x2D0) ? 1 : -1];

#endif /* PVARS_YEEDIL_TROOPER_H */
